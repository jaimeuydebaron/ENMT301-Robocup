#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "task_collection.h"
#include "task_deposit.h"
#include "task_weight_finding.h"

#include "drive_motor.h"
#include "collection_servo.h"
#include "led.h"
#include "sensor.h"
#include "inductive_sensor.h"
#include "colour_sensor.h"
#include "limit_switch.h"
bool hasReturnBase = false;

system_state_t currentState = STATE_INITIAL_WAIT;

colour_sensor_reading_t baseColorReading;

void stateMachineExecute() {

  switch (currentState) {
    case STATE_INITIAL_WAIT: {
      Serial.print("START");  
      delay(3000);
      getColourSensor();
      baseColorReading = currentColourReading;
      collectionServoReset();
      currentState = STATE_DRIVE;
      break;
    }

    case STATE_DRIVE: {
      handleNavigation();  

      if (isWeightdetected()) {
        Serial.println("weight sensors active, ALIGN");
        resetWeightHandling();
        currentState = STATE_ALIGN;
        break;
      }

      if (isLimitSwitchedClosed()) {
        Serial.print("Weight Detected");
        resetWeightHandling();
        currentState = STATE_WEIGHT_DETECTED;
      } else {
        // Serial.print("No Weight Detected");
      }

      if (isHomeBase(baseColorReading) && !hasReturnBase) {
        currentState = STATE_HOME_BASE;
        returnBaseCount++;
      } else if (!(isHomeBase(baseColorReading))) {
        hasReturnBase = false;
      }
      break;
    }

    case STATE_ALIGN: {
      handleWeightDetected();
      break;
    }

    case STATE_WEIGHT_DETECTED: {
      handleWeightCollection();
      if (isHandleingWeightDone()) {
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
