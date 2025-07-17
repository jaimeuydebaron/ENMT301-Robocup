#include "DriveMotor.h"
#include "VL53Module.h"
#include <Servo.h>

Servo myservoA, myservoB;

#define FULL_SPEED_FORWARD 1050
#define FULL_SPEED_BACKWARD 1950
#define HALF_SPEED_FORWARD 1275
#define HALF_SPEED_BACKWARD 1725

void driveMotorInit() {
  myservoA.attach(0);  // Right wheel
  myservoB.attach(1);  // Left wheel
}

void handleObstacleNavigation() {
  // Update the servo positions based on the obstacle sensors
  // obstacleLeft and obstacleRight are boolean values indicating the presence of obstacles
  obstacle_info_t obstacleInfo = getObstacleInfo();
  bool obstacleRight = obstacleInfo.obstacleRight;
  bool obstacleLeft = obstacleInfo.obstacleLeft;

  if (!obstacleRight && !obstacleLeft) {
    //drive forward
    myservoA.writeMicroseconds(FULL_SPEED_FORWARD);  
    myservoB.writeMicroseconds(FULL_SPEED_FORWARD); 

  } else if (obstacleLeft && !obstacleRight) {
    //go right
    myservoA.writeMicroseconds(FULL_SPEED_BACKWARD);  
    myservoB.writeMicroseconds(FULL_SPEED_FORWARD);  

  } else if (obstacleRight && !obstacleLeft) {
    //go left
    myservoA.writeMicroseconds(FULL_SPEED_FORWARD);  
    myservoB.writeMicroseconds(FULL_SPEED_BACKWARD); 

  } else if (obstacleLeft && obstacleRight) {
    //full rotate 
    myservoA.writeMicroseconds(FULL_SPEED_BACKWARD); 
    myservoB.writeMicroseconds(FULL_SPEED_BACKWARD);  
  } 
  
  //else {
    //myservoA.writeMicroseconds(0);
    //myservoB.writeMicroseconds(0);
  //}
}

void stopMotors() {
  myservoA.writeMicroseconds(1500);  
  myservoB.writeMicroseconds(1500);
}


