#include "task_collection.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "robot_state.h"

void handleRealWeightCollection() {

  // stopMotors();

  collectionServoCollect();
  delay(3000); 

  collectionServoReset();
  delay(500);

}

void handleFakeWeight() {
  driveBackward();
  delay(1000);  
  turnRight();
  delay(1000);
  driveForward(); 
}