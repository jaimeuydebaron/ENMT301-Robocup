#include "drive_motor.h"
#include <Servo.h>
#include "Arduino.h"

Servo rightMotor, leftMotor;
#define LVL4_SPEED_ANTCLK_WISE 1100
#define LVL4_SPEED_CLK_WISE 1900

#define FULL_SPEED_ANTCLK_WISE 1010
#define FULL_SPEED_CLK_WISE 1990
#define SHAKE_DELAY_MS 50
#define HALF_SPEED_ANTCLK_WISE 1300
#define HALF_SPEED_CLK_WISE 1700



void initDriveMotor() {
  rightMotor.attach(0);  // Right wheel
  leftMotor.attach(1);   // Left wheel
}

void driveFullForward() {
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
}

void driveFullBackward() {
  rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);
}

void driveForward() {
  rightMotor.writeMicroseconds(LVL4_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(LVL4_SPEED_ANTCLK_WISE);
}

void driveBackward() {
  rightMotor.writeMicroseconds(LVL4_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(LVL4_SPEED_CLK_WISE);
}

void turnRight() {
  rightMotor.writeMicroseconds(LVL4_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(LVL4_SPEED_ANTCLK_WISE);
}

void turnLeft() {
  rightMotor.writeMicroseconds(LVL4_SPEED_CLK_WISE);
  leftMotor.writeMicroseconds(LVL4_SPEED_CLK_WISE);
}

void fullTurnRight() {
  rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);
} 

void fullTurnLeft() {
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

