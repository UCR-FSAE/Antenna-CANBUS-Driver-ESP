#include <Arduino.h>
#include "ESP32_CAN.h"
#include "logging.h"

static ESP32_CAN Can;
static CAN_message_t msg;

void can_init() {
    if (!Can.begin()) {
        Serial.println("CAN init failed!");
        while (1);
    }
    msg.id = 0x67; // TODO: make sure this ID is not already taken
    msg.len = 1;
    msg.buf[0] = 0x00;
    Serial.println("CAN initialized successfully");
}

void start_logging() {
    msg.buf[0] = 0x01;

    Serial.println(Can.write(msg) ? "start command QUEUED" : "start command FAILED");
    Can.printStatus();
}

void stop_logging() {
    msg.buf[0] = 0x00;

    Serial.println(Can.write(msg) ? "stop command QUEUED" : "stop command FAILED");
    Can.printStatus();
}