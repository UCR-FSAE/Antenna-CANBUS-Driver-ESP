#include <Arduino.h>
#include <elapsedMillis.h>

// current_time_ms is always an up-to-date variable storing the elapsed time since startup in milliseconds
elapsedMillis current_time_ms;

void setup() {
    // initialize can - justin
    // initialize telemetry serial - justin
    // initialize buzzer
}

void loop() {
    // if can.update { update can values }
    // if telemetry.update { update telemetry value} - justin

    // if telemetry says "tell daq to log" { can.send(log) } - justin
    // once per second && can.update == true { telemetry.send(can_info) } - justin

    // buzzer stuff
}