#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "sensor.h"
#include "led.h"
#include "inductive_sensor.h"
#include "rear_sorting_servos.h"

system_state_t currentState = STATE_INITIAL_WAIT;

// void handleWeightDetectionAndCollection() {
//   stopMotors();                 // Stop the motors
//   delay(200);                  // Brief pause before collecting
//   collectionServoCollect();    // Collect the item
//   delay(500);                  // Wait for collection to complete
//   collectionServoReset();      // Reset servo to default position
// }

void stateMachineExecute() {
  bool realWeight = getInductiveSensor();
  // Serial.print("\n");
  // Serial.print(inductiveSensorValue);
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
      if (weightSensor < 100) {
        currentState = STATE_WEIGHT_DETECTED;
        // collectionServoCollect();
        // Serial.print("Collecting");
        // setGreen();
        
      }
    }
      break;

    case STATE_WEIGHT_DETECTED: {// Note, this never goes in
      // Serial.print("Collected");
      collectionServoCollect();
      
      if (realWeight) {
        rearSortingArmServoStore();
      } else {
        rearSortingArmServoWaste();
      }
      break;
    }

    case STATE_WEIGHT_COLLECTED:
      //what to do woth weight
      break;

    // case STATE_WEIGHT_DEPOSIT:
    //   //not the weight we need
    //   break;

    default:
      break;
  }

  // LED Debug
  if (currentState == STATE_WEIGHT_DETECTED) {
    setRed(); // Turn off LED
  } else if (currentState == STATE_WEIGHT_COLLECTED) {
    setYellow(); // Turn on LED
  }
}
