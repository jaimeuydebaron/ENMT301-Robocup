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
int returnBaseCount = 0;

void disposeWeight() {
    if (returnBaseCount > 0) {
        switch (currentDepositStage) {
        case IDLE:
            performAction(TURNING, 1500, turnRight);
            if (!actionInProgress) {
                stopMotors();
                currentDepositStage = WAITING;
            }
            break;

        case WAITING:
            performAction(WAITING, 2000, gateServoOpen);
            shakeMotors();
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
