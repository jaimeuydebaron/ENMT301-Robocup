#include "robot_state.h"

// Private includes
#include "task_navigation.h"
#include "drive_motor.h"
// #include "CollectionServo.h"

system_state_t currentState = STATE_INITIAL_WAIT;

// void handleWeightDetectionAndCollection() {
//   stopMotors();                 // Stop the motors
//   delay(200);                  // Brief pause before collecting
//   collectionServoCollect();    // Collect the item
//   delay(500);                  // Wait for collection to complete
//   collectionServoReset();      // Reset servo to default position
// }

void stateMachineExecute() {
  switch (currentState) {
    case STATE_INITIAL_WAIT:
      delay(1000);
      currentState = STATE_DRIVE;
      break;

    case STATE_DRIVE:
      handleObstacleNavigation();  
      break;

    case STATE_WEIGHT_DETECTED:
      // handleWeightDetectionAndCollection();
      currentState = STATE_WEIGHT_COLLECTED;
      break;

    case STATE_WEIGHT_COLLECTED:
      //what to do woth weight
      break;

    case STATE_WEIGHT_DEPOSIT:
      //not the weight we need
      break;

    default:
      break;
  }
}
