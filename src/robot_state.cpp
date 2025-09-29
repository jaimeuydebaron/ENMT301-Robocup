#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "task_collection.h"
#include "task_deposit.h"

#include "drive_motor.h"
#include "collection_servo.h"
#include "led.h"
#include "sensor.h"
#include "inductive_sensor.h"
#include "colour_sensor.h"
#include "limit_switch.h"
bool hasReturnBase = false;
bool hasLeftBase = false;

system_state_t currentState = STATE_INITIAL_WAIT;

colour_sensor_reading_t baseColorReading;

void stateMachineExecute() {
  switch (currentState) {
    case STATE_INITIAL_WAIT: {
      Serial.print("START");  
      delay(1000);
      getColourSensor();
      baseColorReading = currentColourReading;
      collectionServoReset();
      currentState = STATE_DRIVE;
      break;
    }

    case STATE_DRIVE: {
      handleNavigation();  
      // updateLED();
      if (isLimitSwitchedClosed()) {
          Serial.print("Weight Detected");
          resetWeightHandling();
          currentState = STATE_WEIGHT_DETECTED;
      }

      // Detect if robot has left base at least once
      if (!isHomeBase(baseColorReading)) {
          hasLeftBase = true;     // now robot is eligible to re-detect home later
          hasReturnBase = false;  // reset base latch
      }

      // Only enter HOME BASE state if we have left at least once
      if (isHomeBase(baseColorReading) && hasLeftBase && !hasReturnBase) {
          currentState = STATE_HOME_BASE;
          returnBaseCount++;
      }
      break;
    } 

    case STATE_WEIGHT_DETECTED: {
        if (collectedWeightCount < MAX_WEIGHT_COLLECTIONS) {
            handleWeightCollection();
            if (isHandleingWeightDone()) {
                resetNav();
                currentState = STATE_DRIVE;
            }
        } else {
            Serial.println("Max weight collections reached, skipping");
            collectionServoCollect();
            resetNav();
            currentState = STATE_DRIVE;
        }
        break;
    }

    case STATE_WEIGHT_COLLECTED: 
      //what to do woth weight
      break;

    case STATE_HOME_BASE: {
      // Serial.println("HOME BASE HOME BASE HOME BASE");
      disposeWeight();
      hasReturnBase = true;
      if (currentDepositStage == CLOSING || returnBaseCount == 0) {
        currentDepositStage = IDLE;
        resetNav();
        currentState = STATE_DRIVE;
      }
      break;
    }
    
    default:
      break;
  }
}
