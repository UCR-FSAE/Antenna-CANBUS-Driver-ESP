#include "buzzer.h"

bool vcu_buzzer_command = false;
uint32_t buzzer_start_time = 0;

void buzzer_init() {
    pinMode(OUTPUT, BUZZER_PIN);
}

// returns false when buzzer timer stops
void buzz_for_seconds(uint8_t duration, elapsedMillis& board_time) {
    if(digitalRead(BUZZER_PIN)) {  // if buzzer is buzzing, check to see if timer is done
        if ((board_time - buzzer_start_time) > (duration * 1000)) {
            digitalWrite(BUZZER_PIN, LOW);
            vcu_buzzer_command = false;
        }
    } else {  // if buzzer is not buzzing, but this function has been called, then it needs to be buzzing
        buzzer_start_time = board_time;
        digitalWrite(BUZZER_PIN, HIGH);
    }

}