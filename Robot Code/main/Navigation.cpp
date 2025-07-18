#include "Navigation.h"
#include "DriveMotor.h"
#include "VL53Module.h"
#include <Servo.h>


void handleObstacleNavigation() {
  // Update the servo positions based on the obstacle sensors
  // obstacleLeft and obstacleRight are boolean values indicating the presence of obstacles
  obstacle_info_t obstacleInfo = getObstacleInfo();
  bool obstacleRight = obstacleInfo.obstacleRight;
  bool obstacleLeft = obstacleInfo.obstacleLeft;

  if (!obstacleRight && !obstacleLeft) {
    // Drive forward
    driveForward();
    Serial.print("\n DRIVE: FORWARD"); 

  } else if (obstacleLeft && !obstacleRight) {
    // Turn right
    turnRight();
    Serial.print("\n DRIVE: RIGHT");

  } else if (obstacleRight && !obstacleLeft) {
    // Turn left
    turnLeft();
    Serial.print("\n DRIVE: LEFT"); 

  } else if (obstacleLeft && obstacleRight) {
    // Reverse the robot
    driveBackward();
    Serial.print("\n DRIVE: BACK");
  }
}


