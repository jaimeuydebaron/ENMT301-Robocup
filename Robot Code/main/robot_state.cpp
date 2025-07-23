#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "sensor.h"
#include "led.h"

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
      int weightSensor = getWeightSensor();
      Serial.print("\nWeight Sensor: ");
      Serial.println(weightSensor);
      setGreen();
      // if (weightSensor < 100) {
      //   currentState = STATE_WEIGHT_DETECTED;
      // }
      break;
    }

    case STATE_WEIGHT_DETECTED: {
      Serial.print("Collected");
      collectionServoCollect();
      currentState = STATE_WEIGHT_COLLECTED;
      setYellow();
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
