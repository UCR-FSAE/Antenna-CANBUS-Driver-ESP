#pragma once
#include <elapsedMillis.h>

// gotta update
#define BUZZER_PIN 100

extern bool vcu_buzzer_command;
extern uint32_t buzzer_start_time;

void buzzer_init();

void buzz_for_seconds(uint8_t duration, elapsedMillis& board_time);