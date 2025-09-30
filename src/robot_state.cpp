#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "task_collection.h"
#include "task_deposit.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "sensor.h"
#include "inductive_sensor.h"
#include "colour_sensor.h"
#include "limit_switch.h"

// Flags for base detection
bool hasReturnBase = false; // True if robot has returned to base
bool hasLeftBase = false;   // True if robot has left base at least once

// Current state of the robot
system_state_t currentState = STATE_INITIAL_WAIT;

// Store color reading of home base
colour_sensor_reading_t baseColorReading;

// Main robot state machine execution
void stateMachineExecute() {

    switch (currentState) {

        case STATE_INITIAL_WAIT: {
            Serial.print("START");  
            delay(3000);                       // Wait before starting
            getColourSensor();                 // Read base color
            baseColorReading = currentColourReading;
            collectionServoReset();            // Ensure servo is reset
            currentState = STATE_DRIVE;        // Move to driving state
            break;
        }

        case STATE_DRIVE: {
            handleNavigation();                // Normal navigation handling

            if (isLimitSwitchedClosed()) {    // Detect weight presence
                Serial.print("Weight Detected");
                resetWeightHandling();        // Reset weight handling state
                currentState = STATE_WEIGHT_DETECTED;
            }

            // Detect if robot has left base at least once
            if (!isHomeBase(baseColorReading)) {
                hasLeftBase = true;           // Robot has left base
                hasReturnBase = false;        // Reset return latch
            }

            // Enter HOME BASE state only if left base and returned
            if (isHomeBase(baseColorReading) && hasLeftBase && !hasReturnBase) {
                currentState = STATE_HOME_BASE;
                returnBaseCount++;            // Increment return count
            }
            break;
        } 

        case STATE_WEIGHT_DETECTED: {
            if (collectedWeightCount < MAX_WEIGHT_COLLECTIONS) {
                handleWeightCollection();     // Process weight collection
                if (isHandleingWeightDone()) {
                    resetNav();              // Reset navigation after collection
                    currentState = STATE_DRIVE;
                }
            } else {
                Serial.println("Max weight collections reached, skipping");
                collectionServoCollect();     // Lock servo
                resetNav();                  // Reset navigation
                currentState = STATE_DRIVE;
            }
            break;
        }

        case STATE_WEIGHT_COLLECTED: 
            // Placeholder: actions to perform once weight is collected
            break;

        case STATE_HOME_BASE: {
            resetMaxWeightSystem();        // Reset max weight tracking system
            disposeWeight();                  // Deposit collected weights
            hasReturnBase = true;             // Mark base as returned
            if (currentDepositStage == CLOSING || returnBaseCount == 0) {
                currentDepositStage = IDLE;   // Reset deposit stage
                resetNav();                  // Reset navigation
                currentState = STATE_DRIVE;  // Resume driving
            }
            break;
        }

        default:
            break; // Catch-all default case
    }
}
