#pragma once
#include <Arduino.h>

// page 180, used in both telemetry_send.cpp and telemetry_receive.cpp
constexpr uint8_t START_DELIMITER = 0x7E;

// in the future these 3 will be used in telemetry_receive
// Custom payload identifiers. I made these values myself so you wont find these in the data sheet thing
constexpr uint8_t INVERTER_DATA = 0x01;
constexpr uint8_t CAR_SPEED_DATA = 0x02;
constexpr uint8_t BMS_DATA = 0x03;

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

extern InverterData inverter;
extern BMSData bms;
extern uint16_t carSpeed;

void telemetry_init();

bool telemetry_read_logging_command(bool &start);

// Sending
void telemetry_send(const uint8_t* payload,
                    uint16_t payloadLength,
                    uint8_t payload_type);

// these 3 will call telemetry_send at the end
void send_inverter_data();
void send_car_speed();
void send_bms_data();