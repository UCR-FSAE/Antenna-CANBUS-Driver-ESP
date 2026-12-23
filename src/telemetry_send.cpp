#include "telemetry.h"


// MUST CHANGE!!!!!!!!
constexpr uint64_t ADDRESS_OF_PITSIDE_XBEE = 0x0202020202020202;

// XBee Transmit Request configuration
// Page 190
constexpr uint8_t TRANSMIT_REQUEST = 0x10;
constexpr uint8_t BROADCAST_RADIUS = 0x00;
constexpr uint8_t TRANSMIT_OPTIONS = 0x00;

// Maximum outgoing RF payload supported by our code
constexpr uint16_t MAX_PAYLOAD_SIZE = 64;

struct InverterData {
    uint16_t value1;
    uint16_t value2;
    uint16_t value3;
};

struct BMSData {
    uint16_t value1;
    uint16_t value2;
    uint16_t value3;
};

static InverterData inverter = {};

static BMSData bms = {};

static uint16_t carSpeed = 0;


void telemetry_send(const uint8_t* payload,
                    uint16_t payloadLength,
                    uint8_t payload_type) {

    if (payload == nullptr ||
        payloadLength == 0 ||
        payloadLength > MAX_PAYLOAD_SIZE) {
        return;
    }

    uint16_t frameLength = 14 + payloadLength;
    uint16_t totalLength = frameLength + 4;

    uint8_t frame[MAX_PAYLOAD_SIZE + 18] = {};

    // Start delimiter
    frame[0] = START_DELIMITER;

    // Length
    frame[1] = frameLength >> 8;
    frame[2] = frameLength & 0xFF;

    // Frame type
    frame[3] = TRANSMIT_REQUEST;

    // Frame ID
    frame[4] = payload_type;

    // 64-bit destination address
    for (int i = 0; i < 8; i++) {
        frame[5 + i] =
            (ADDRESS_OF_PITSIDE_XBEE >> (56 - 8 * i)) & 0xFF;
    }

    // Reserved bytes
    frame[13] = 0xFF;
    frame[14] = 0xFE;

    // Broadcast radius
    frame[15] = BROADCAST_RADIUS;

    // Transmit options
    frame[16] = TRANSMIT_OPTIONS;

    // RF payload
    for (int i = 0; i < payloadLength; i++) {
        frame[17 + i] = payload[i];
    }

    // Calculate checksum
    uint8_t checksum = 0;

    for (int i = 3; i < totalLength - 1; i++) {
        checksum += frame[i];
    }

    frame[totalLength - 1] = 0xFF - checksum;

    // Send complete API frame to the XBee
    Serial1.write(frame, totalLength);
}


void send_inverter_data() {

    uint8_t payload[7];

    // Payload identifier
    payload[0] = INVERTER_DATA;

    // Value 1
    payload[1] = inverter.value1 & 0xFF;
    payload[2] = inverter.value1 >> 8;

    // Value 2
    payload[3] = inverter.value2 & 0xFF;
    payload[4] = inverter.value2 >> 8;

    // Value 3
    payload[5] = inverter.value3 & 0xFF;
    payload[6] = inverter.value3 >> 8;

    telemetry_send(payload, sizeof(payload), INVERTER_DATA);
}


void send_car_speed() {

    uint8_t payload[3];

    // Payload identifier
    payload[0] = CAR_SPEED_DATA;

    // Car speed
    payload[1] = carSpeed & 0xFF;
    payload[2] = carSpeed >> 8;

    telemetry_send(payload, sizeof(payload), CAR_SPEED_DATA);
}


void send_bms_data() {

    uint8_t payload[7];

    // Payload identifier
    payload[0] = BMS_DATA;

    // Value 1
    payload[1] = bms.value1 & 0xFF;
    payload[2] = bms.value1 >> 8;

    // Value 2
    payload[3] = bms.value2 & 0xFF;
    payload[4] = bms.value2 >> 8;

    // Value 3
    payload[5] = bms.value3 & 0xFF;
    payload[6] = bms.value3 >> 8;

    telemetry_send(payload, sizeof(payload), BMS_DATA);
}
