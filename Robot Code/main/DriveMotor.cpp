#include "VL53Module.h"
#include <Servo.h>

Servo rightMotor, leftMotor;
#define FULL_SPEED_ANTCLK_WISE 1050
#define FULL_SPEED_CLK_WISE 1950

#define HALF_SPEED_ANTCLK_WISE 1275
#define HALF_SPEED_CLK_WISE 1725

void driveMotorInit() {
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

void driveFrontLeft() {
  rightMotor.writeMicroseconds(HALF_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
}

void driveFrontRight() {
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(HALF_SPEED_ANTCLK_WISE);
}

void stopMotors() {
  rightMotor.writeMicroseconds(1500);  // Stop right motor
  leftMotor.writeMicroseconds(1500);   // Stop left motor
}



