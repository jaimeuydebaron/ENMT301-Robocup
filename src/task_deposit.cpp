#include "task_deposit.h"
#include <Arduino.h>
#include "gate_servo.h"
#include "drive_motor.h"
#include "task_collection.h"

unsigned long gateOpenTime = 0;
DepositStage currentDepositStage = IDLE;

// Track action timing
bool actionInProgress = false;
unsigned long depositActionStartTime = 0;
unsigned long actionDuration = 0;
int returnBaseCount = 0;

// --- shake state vars ---
static bool shakeForward = false;
static unsigned long lastShakeTime = 0;
static const unsigned long SHAKE_INTERVAL_MS = 100;  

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

void shakeMotors() {
  unsigned long now = millis();

  if (now - lastShakeTime >= SHAKE_INTERVAL_MS) {
    lastShakeTime = now;

    if (shakeForward) {
      // gentle forward nudge
      driveForward();
    } else {
      // gentle backward nudge
      driveBackward();
    }
    shakeForward = !shakeForward;  // toggle direction each tick
  }

  resetCollectedWeightCounter();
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
