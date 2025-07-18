#include "DriveMotor.h"
#include "VL53Module.h"
#include <Servo.h>

Servo rightMotor, leftMotor;

#define FULL_SPEED_ANTCLK_WISE 1050
#define FULL_SPEED_CLK_WISE 1950
#define HALF_SPEED_FORWARD 1275
#define HALF_SPEED_BACKWARD 1725

void driveMotorInit() {
  rightMotor.attach(0);  // Right wheel
  leftMotor.attach(1);  // Left wheel
}

void handleObstacleNavigation() {
  // Update the servo positions based on the obstacle sensors
  // obstacleLeft and obstacleRight are boolean values indicating the presence of obstacles
  obstacle_info_t obstacleInfo = getObstacleInfo();
  bool obstacleRight = obstacleInfo.obstacleRight;
  bool obstacleLeft = obstacleInfo.obstacleLeft;

  if (!obstacleRight && !obstacleLeft) {
    // Drive forward
    rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);  
    leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
    Serial.print("\n DRIVE: FORWARD"); 

  } else if (obstacleLeft && !obstacleRight) {
    // Turn right
    rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);  
    leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);  
    Serial.print("\n DRIVE: RIGHT");

  } else if (obstacleRight && !obstacleLeft) {
    // Turn left
    rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);  
    leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
    Serial.print("\n DRIVE: LEFT"); 

  } else if (obstacleLeft && obstacleRight) {
    // Reverse the robot
    rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE); 
    leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
    Serial.print("\n DRIVE: BACK");
  }
}

void stopMotors() {
  rightMotor.writeMicroseconds(1500);  
  leftMotor.writeMicroseconds(1500);
}


