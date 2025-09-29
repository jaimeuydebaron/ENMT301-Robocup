#include "task_deposit.h"
#include <Arduino.h>
#include "gate_servo.h"
#include "drive_motor.h"
#include "task_collection.h"

// Deposit timing variables
unsigned long gateOpenTime = 0;
DepositStage currentDepositStage = IDLE;

// Track action timing
bool actionInProgress = false;
unsigned long depositActionStartTime = 0;
unsigned long actionDuration = 0;

// Track number of returns to base
int returnBaseCount = 0;

// Shake state variables
static bool shakeForward = false;
static unsigned long lastShakeTime = 0;
static const unsigned long SHAKE_INTERVAL_MS = 100; // Time between shake nudges

// Dispose weight sequence
void disposeWeight() {
    if (returnBaseCount > 0) {
        switch (currentDepositStage) {
        case IDLE:
            performAction(TURNING, 1500, turnRight); // Turn robot before depositing
            if (!actionInProgress) {
                stopMotors(); // Stop after turning
                currentDepositStage = WAITING; // Move to waiting stage
            }
            break;

        case WAITING:
            performAction(WAITING, 3000, gateServoOpen); // Open gate
            shakeMotors(); // Shake weight to encourage drop
            if (!actionInProgress) {
                gateServoReset(); // Close gate after depositing
                currentDepositStage = CLOSING; // Move to closing stage
            }
            break;

        case CLOSING:
            currentDepositStage = IDLE; // Sequence done, reset stage
            break;

        default:
            break;
        }   
    }
}

// Shake motors gently to encourage weight release
void shakeMotors() {
    unsigned long now = millis();

    if (now - lastShakeTime >= SHAKE_INTERVAL_MS) {
        lastShakeTime = now;

        if (shakeForward) driveFullForward(); // Gentle forward nudge
        else driveFullBackward(); // Gentle backward nudge

        shakeForward = !shakeForward; // Toggle direction each tick
    }

    resetCollectedWeightCounter(); // Reset collected weight counter after shake
}

// Perform a timed action (turn, gate open, etc.)
void performAction(DepositStage stage, unsigned long durationMs, void (*actionFunc)()) {
    unsigned long now = millis();

    if (!actionInProgress) {
        actionFunc(); // Start the action
        depositActionStartTime = now; // Record start time
        actionDuration = durationMs; // Set duration
        actionInProgress = true;
    } else if (now - depositActionStartTime >= actionDuration) {
        actionInProgress = false; // Action finished
    }
}
