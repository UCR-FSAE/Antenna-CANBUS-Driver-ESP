#include "telemetry.h"

// UART configuration
constexpr int ESP32TX = 43; // will be connected to pin3/DIN on XBee
constexpr int ESP32RX = 44; // will be connected to pin2/DOUT on XBee
constexpr int XBEE_BAUD = 9600;

// page 216
constexpr uint8_t RECEIVE_PACKET = 0x90;

// MUST CHANGE!!!!!!!!
constexpr uint8_t LOGGING_COMMAND = 0x67;

// MUST CHANGE!!!!!!!!
constexpr uint64_t ADDRESS_OF_CAR_XBEE = 0x0101010101010101;

// page 95 maximum payload
constexpr uint16_t MAX_FRAME_SIZE = 256;

enum class ReceiveState {
    WAIT,
    LENGTH_MSB,
    LENGTH_LSB,
    FRAME_DATA,
    CHECKSUM
};

static ReceiveState state = ReceiveState::WAIT;

static uint16_t frameLength = 0;
static uint16_t frameIndex = 0;
static uint8_t frameData[MAX_FRAME_SIZE];
static uint8_t checksum = 0;
static uint32_t lastByteTime = 0;


void telemetry_init() { 
    Serial1.begin(
        XBEE_BAUD,
        SERIAL_8N1,
        ESP32RX,
        ESP32TX
    );

    state = ReceiveState::WAIT;
}

bool telemetry_read_logging_command(bool &start) {

    // Reset an incomplete frame after a timeout
    if (state != ReceiveState::WAIT &&
        millis() - lastByteTime > 500) {

        state = ReceiveState::WAIT;
    }

    while (Serial1.available() > 0) {

        int received = Serial1.read();

        // this shouldn't be necessary since we are already checcking "Serial1.available() > 0" but just for double safety
        if (received < 0) {
            break;
        }

        uint8_t byte = (uint8_t)received;
        lastByteTime = millis();

        switch (state) {

            case ReceiveState::WAIT:

                if (byte == START_DELIMITER) {
                    frameLength = 0;
                    frameIndex = 0;
                    checksum = 0;

                    state = ReceiveState::LENGTH_MSB;
                }

                break;

            case ReceiveState::LENGTH_MSB:
                // if this case hits then the byte will always be 0 
                // for our start / stop logging command
                frameLength = byte << 8; // so in a way this line of code is not nescessary until the pit side starts sending more lengthy commands

                state = ReceiveState::LENGTH_LSB;

                break;

            case ReceiveState::LENGTH_LSB:

                frameLength |= byte; // bitwise OR to the frame length

                // this if statement should never hit unless the message got corrupted
                if (frameLength == 0 ||
                    frameLength > MAX_FRAME_SIZE) {

                    state = ReceiveState::WAIT;

                } else {
                    state = ReceiveState::FRAME_DATA;
                }

                break;

            case ReceiveState::FRAME_DATA:

                frameData[frameIndex] = byte;
                frameIndex++;

                checksum += byte;

                if (frameIndex == frameLength) {
                    state = ReceiveState::CHECKSUM;
                }

                break;

            case ReceiveState::CHECKSUM: {

                state = ReceiveState::WAIT;

                // Validate checksum
                // source: Digi XBee XR 900 RF Module User Guide
                // page 216
                // checksum byte is defined as "0xFF minus the 8-bit sum of bytes from offset 3 to this byte"
                // in other words it is 255 - (sum of bytes from length bytes to checksum byte, excluding both length and checksum bytes)
                if ((uint8_t)(checksum + byte) != 0xFF) {
                    break;
                }

                // Validate frame length
                // this is a if statement that idk if we should put it bc later on if we descide to
                // send other commands other than logging that could be bigger than 14 bytes
                if (frameLength != 14) {
                    break;
                }

                if (frameData[0] != RECEIVE_PACKET) {
                    break;
                }

                // grab source address
                uint64_t source = 0;
                for (int i = 1; i <= 8; i++) {
                    source = (source << 8) | frameData[i];
                }

                // make sure addresses match
                // since some other team could try to sabbatoge us
                if (source != ADDRESS_OF_CAR_XBEE) {
                    break;
                }

                // Validate application packet type
                // again, for the following 3 if statements this code would change if/when 
                // we descide to be able to receive other types of commnads from the pit
                if (frameData[12] != LOGGING_COMMAND) {
                    break;
                }


                if (frameData[13] == 0x01) {
                    start = true;
                    return true;
                }

                if (frameData[13] == 0x00) {
                    start = false;
                    return true;
                }

                break;
            }
        }
    }

    return false;
}
