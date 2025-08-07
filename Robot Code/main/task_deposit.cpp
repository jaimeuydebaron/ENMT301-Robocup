#include "task_deposit.h"
#include <Arduino.h>
#include "gate_servo.h"
#include "drive_motor.h"

unsigned long gateOpenTime = 0;
deposit_stage_t deposit_stage = IDLE;

void disposeWeight() {
    switch (deposit_stage) {
        case IDLE:
            stopMotors();
            gateServoOpen();
            gateOpenTime = millis();
            deposit_stage = WAITING;
            break;

        case WAITING:
            if (millis() - gateOpenTime >= 2000) {
                gateServoReset();
                deposit_stage = CLOSING;
            }
            break;

        case CLOSING:
            gateServoReset();
            break;
    }
}
