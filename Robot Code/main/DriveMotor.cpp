#include "DriveMotor.h"


DriveMotorModule::DriveMotorModule() {}

void DriveMotorModule::begin() {
  myservoA.attach(0);  // Right wheel
  myservoB.attach(1);  // Left wheel
}

void DriveMotorModule::update(int rightSensor, int rightMidSensor, int leftSensor, int leftMidSensor) {
  bool obstacleRight = (rightSensor < 300) || (rightMidSensor < 300);
  bool obstacleLeft = (leftSensor > 300) || (leftMidSensor < 300);

  if (!obstacleRight && !obstacleLeft) {

    myservoA.writeMicroseconds(1050);  
    myservoB.writeMicroseconds(1050); 

  } else if (obstacleLeft && !obstacleRight) {

    myservoA.writeMicroseconds(1950);  
    myservoB.writeMicroseconds(1050);  
  }
  else if (obstacleRight && !obstacleLeft) {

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
