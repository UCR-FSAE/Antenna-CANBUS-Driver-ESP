#pragma once
#include <Arduino.h>

void telemetry_init();

bool telemetry_read_logging_command(bool &start);