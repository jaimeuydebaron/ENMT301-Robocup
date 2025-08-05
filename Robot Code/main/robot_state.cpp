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
#include "task_homebase.h"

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

      if (isLimitSwitchedClosed()) {
        Serial.print("Weight Detected");
        currentState = STATE_WEIGHT_DETECTED;
      } else {
        Serial.print("No Weight Detected");
      }

      // Every 2 seconds, check and print homebase status
      static unsigned long lastHomebaseCheck = 0;
      if (millis() - lastHomebaseCheck >= 2000) {
        lastHomebaseCheck = millis();
        
        getColourSensor();  // trigger isHomeBase() 
        isHomeBase();  // Check if homebase is detected
      }

      break;
}

    case STATE_WEIGHT_DETECTED: {
      handleWeightCollection();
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
