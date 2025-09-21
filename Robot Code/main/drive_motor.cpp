#include "drive_motor.h"
#include <Servo.h>

Servo rightMotor, leftMotor;
#define FULL_SPEED_ANTCLK_WISE 1010
#define FULL_SPEED_CLK_WISE 1990

#define HALF_SPEED_ANTCLK_WISE 1200
#define HALF_SPEED_CLK_WISE 1800

void initDriveMotor() {
  rightMotor.attach(0);  // Right wheel
  leftMotor.attach(1);   // Left wheel
}

void driveForward() {
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
}

void driveBackward() {
  rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
}

void turnRight() {
  rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
}

void turnLeft() {
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
}

void driveForwardLeft() {
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(HALF_SPEED_ANTCLK_WISE);
}

void driveForwardRight() {
  rightMotor.writeMicroseconds(HALF_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
}

void stopMotors() {
  rightMotor.writeMicroseconds(1500);  // Stop right motor
  leftMotor.writeMicroseconds(1500);   // Stop left motor
}


/*
  need to add two more action so the robot would stop one motor and turn towards one direction
*/
