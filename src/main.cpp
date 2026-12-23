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

    // buzzer stuff
}