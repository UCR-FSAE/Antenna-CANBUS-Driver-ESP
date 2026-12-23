#include <Arduino.h>
#include <elapsedMillis.h>
#include "telemetry.h"
#include "logging.h"

// current_time_ms is always an up-to-date variable storing the elapsed time since startup in milliseconds
elapsedMillis current_time_ms;

void setup() {
    // initialize can - justin
    can_init();
    // initialize telemetry serial - justin
    telemetry_init();
    // initialize buzzer
}

void loop() {
    // if can.update { update can values }
    // if telemetry.update { update telemetry value} - justin

    // if telemetry says "tell daq to log" { can.send(log) } - justin
    bool start; // true means START logging ; false mean STOP logging
    // if telemetry says "tell daq to start OR stop logging" { can.send(log) }
    if (telemetry_read_logging_command(start)) {
        if (start) {
            start_logging();
        } else {
            stop_logging();
        }
    }

    // once per second && can.update == true { telemetry.send(can_info) } - justin
    // the only things that we are missing is checking if CAN actually did update
    // then we would have to change the values of inverter, speed, and bms 
    // before calling send_inverter_data(), send_car_speed(), and send_bms_data()
    // another node:
    // if we need to send more or less than 3 bytes of data for the (inverter OR bms) then
    // (send_inverter_data() AND inverter) OR (send_bms_data() AND bms) need to be updated
    if (current_time_ms >= 1000) {
        send_inverter_data();
        send_car_speed();
        send_bms_data();

        current_time_ms = 0
    }

    // buzzer stuff
}