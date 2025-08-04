#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "sensor.h"
#include "led.h"
#include "limit_switch.h"
#include "inductive_sensor.h"
#include "task_collection.h"
#include "colour_sensor.h"

system_state_t currentState = STATE_INITIAL_WAIT;

void stateMachineExecute() {

  switch (currentState) {
    case STATE_INITIAL_WAIT: {
      Serial.print("START");
      delay(3000);
      getInitialColourSensor();
      collectionServoReset();
      currentState = STATE_DRIVE;
      break;
    }

    case STATE_DRIVE: {
      handleObstacleNavigation();  

      // Update current sensor information
      bool weightSensorState = getLimitSwitchState();

      if (weightSensorState) {
        // Serial.print("Weight Detected");
        currentState = STATE_WEIGHT_DETECTED;
      } else {
        // Serial.print("No Weight Detected");
      }

      // Update if we are at home base
      bool homeBaseDetected = getHomeBaseDetection();

      if (homeBaseDetected) {
        Serial.println("Home Base Detected");
        currentState = STATE_HOME_BASE;
      } else {
        // Serial.println("No Home Base Detected");
      }
    
      break;
    }

    case STATE_WEIGHT_DETECTED: {
      weight_type_t weightType = getInductiveSensor();
      Serial.print("Weight type value: ");
      Serial.println(weightType);  // This will be 0 or 1 usually

      switch (weightType) {
        case REAL_WEIGHT:
          Serial.println("Real Weight Detected");
          handleRealWeightCollection();
          Serial.println("Real weight collected");
          currentState = STATE_DRIVE;
          break;

        case FAKE_WEIGHT:
          Serial.println("Fake Weight Detected");
          handleFakeWeight();
          currentState = STATE_DRIVE;
          Serial.println("Fake weight handled");
          break;

        default:
          Serial.println("Unknown Weight Type");
          currentState = STATE_DRIVE;
          break;
      }
      break;
    }

    // case STATE_WEIGHT_COLLECTED:
    //   //what to do woth weight
    //   break;

    case STATE_HOME_BASE: {
      Serial.println("HOME BASE HOME BASE HOME BASE");
      break;
    }
    default:
      break;
  }
}
