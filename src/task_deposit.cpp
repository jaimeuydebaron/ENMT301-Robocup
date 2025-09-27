#include "task_deposit.h"
#include <Arduino.h>
#include "gate_servo.h"
#include "drive_motor.h"

unsigned long gateOpenTime = 0;
DepositStage currentDepositStage = IDLE;

// Track action timing
bool actionInProgress = false;
unsigned long depositActionStartTime = 0;
unsigned long actionDuration = 0;

void disposeWeight() {
    switch (currentDepositStage) {
        case IDLE:
            performAction(TURNING, 2000, turnRight);
            if (!actionInProgress) {
                stopMotors();
                currentDepositStage = WAITING;
            }
            break;

        case WAITING:
            performAction(WAITING, 1000,  gateServoOpen);
            if (!actionInProgress) {
                gateServoReset();
                currentDepositStage = CLOSING;
            }
            break;

        case CLOSING:
            // Sequence done
            currentDepositStage = IDLE;
            break;

        default:
            break;
    }
}

void performAction(DepositStage stage, unsigned long durationMs, void (*actionFunc)())
{
    unsigned long now = millis();

    if (!actionInProgress) {
        // Start the action
        actionFunc();                
        depositActionStartTime = now;
        actionDuration = durationMs;
        actionInProgress = true;
    } else if (now - depositActionStartTime >= actionDuration) {
        // Action finished
        actionInProgress = false;
    }
}
