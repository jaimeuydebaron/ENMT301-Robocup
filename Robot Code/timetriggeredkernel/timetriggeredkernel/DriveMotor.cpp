#include "DriveMotor.h"
#include "VL53Module.h"
#include <Servo.h>

Servo myservoA, myservoB;

void driveMotorInit() {
  myservoA.attach(0);  // Right wheel
  myservoB.attach(1);  // Left wheel
}

void driveMotorUpdate() {
  // Update the servo positions based on the obstacle sensors
  // obstacleLeft and obstacleRight are boolean values indicating the presence of obstacles
  obstacle_info_t obstacleInfo = getObstacleInfo();
  bool obstacleRight = obstacleInfo.obstacleRight;
  bool obstacleLeft = obstacleInfo.obstacleLeft;

  if (!obstacleRight && !obstacleLeft) {
    myservoA.writeMicroseconds(1050);  
    myservoB.writeMicroseconds(1050); 
  } else if (obstacleLeft && !obstacleRight) {
    myservoA.writeMicroseconds(1950);  
    myservoB.writeMicroseconds(1050);  
  } else if (obstacleRight && !obstacleLeft) {
    myservoA.writeMicroseconds(1050);  
    myservoB.writeMicroseconds(1950); 
  } else if (obstacleLeft && obstacleRight) {
    myservoA.writeMicroseconds(1950); 
    myservoB.writeMicroseconds(1950);  
  } else {
    myservoA.writeMicroseconds(0);
    myservoB.writeMicroseconds(0);
  }
}

  // bool obstacleRight = (rightSensor < 300) || (rightMidSensor < 300);
  // bool obstacleLeft = (leftSensor > 300) || (leftMidSensor < 300);
