#include <Arduino.h>
#include "ESP32_CAN.h"
#include "logging.h"

// for CAN reading
#include "buzzer.h"
#include "telemetry.h"

static ESP32_CAN Can;
static CAN_message_t tx_msg;
static CAN_message_t rx_msg;

void can_init() {
    if (!Can.begin()) {
        Serial.println("CAN init failed!");
        while (1);
    }
    tx_msg.id = 0x67; // TODO: make sure this ID is not already taken
    tx_msg.len = 1;
    tx_msg.buf[0] = 0x00;
    Serial.println("CAN initialized successfully");
}

// MUST UPDATE MESSAGE IDs and make actual parser
void can_update(){
    if (Can.read(rx_msg)){
        if (rx_msg.id == 0x00) { // vcu msg
            vcu_buzzer_command = rx_msg.buf[0];
        } else if (rx_msg.id == 0x01) { // inverter msg
            // update inverter data values
        } else if (rx_msg.id == 0x02) { // daq msg
            carSpeed = rx_msg.buf[0];
        } else if (rx_msg.id == 0x03) { // bms_temp
            bms.value1 = rx_msg.buf[0];
        } else if (rx_msg.id == 0x04) { // bms_V/A
            bms.value2 = rx_msg.buf[0];
        } else if (rx_msg.id == 0x05) { // bms_SOC
            bms.value3 = rx_msg.buf[0];
        } else if (rx_msg.id == 0x06) { // bms_faults
        }
    }
}

void start_logging() {
    tx_msg.buf[0] = 0x01;

    Serial.println(Can.write(tx_msg) ? "start command QUEUED" : "start command FAILED");
    Can.printStatus();
}

void stop_logging() {
    tx_msg.buf[0] = 0x00;

    Serial.println(Can.write(tx_msg) ? "stop command QUEUED" : "stop command FAILED");
    Can.printStatus();
}