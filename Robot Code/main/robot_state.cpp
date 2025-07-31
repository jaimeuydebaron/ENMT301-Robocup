#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "sensor.h"
#include "led.h"
#include "limit_switch.h"
#include "inductive_sensor.h"

system_state_t currentState = STATE_INITIAL_WAIT;

void stateMachineExecute() {




  switch (currentState) {
    case STATE_INITIAL_WAIT: {
      Serial.print("START");
      delay(3000);
      
      collectionServoReset();
      currentState = STATE_DRIVE;
      break;
    }

    case STATE_DRIVE: {
      handleObstacleNavigation();  

      // Update current sensor information
      bool weightSensorState = getLimitSwitchState();

      if (weightSensorState) {
        Serial.print("Weight Detected");
        currentState = STATE_WEIGHT_DETECTED;
      } else {
        Serial.print("No Weight Detected");
      }
      break;
    }

    case STATE_WEIGHT_DETECTED: {
      bool weightType = getInductiveSensor();

      switch (weightType) {
        case REAL_WEIGHT:
          Serial.print("Real Weight Detected");
          collectionServoCollect();
          break;

        case FAKE_WEIGHT:
          Serial.print("Fake Weight Detected");
          // Add logic to handle fake weight
          break;

        default:
          Serial.print("Unknown Weight Type");
          break;
      }
      break;
    }

    // case STATE_WEIGHT_COLLECTED:
    //   //what to do woth weight
    //   break;

    // case STATE_WEIGHT_DEPOSIT:
    //   //not the weight we need
    //   break;

    default:
      break;
  }
}
