#include "drive_motor.h"
#include <Servo.h>
#include "Arduino.h"

Servo rightMotor, leftMotor;
#define FULL_SPEED_ANTCLK_WISE 1010
#define FULL_SPEED_CLK_WISE 1990

#define SHAKE_FULL_SPEED_ANTCLK_WISE 1050
#define SHAKE_FULL_SPEED_CLK_WISE 1950
#define SHAKE_DELAY_MS 200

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

void shakeMotors() {
  // put your main code here, to run repeatedly:
  rightMotor.writeMicroseconds(FULL_SPEED_CLK_WISE); // Set the servo to 90 degrees
  leftMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE); // Set the servo to 90 degrees
  delay(SHAKE_DELAY_MS);        // Wait for a second
  rightMotor.writeMicroseconds(FULL_SPEED_ANTCLK_WISE);  // Set the servo to 0 degrees
  leftMotor.writeMicroseconds(FULL_SPEED_CLK_WISE);  // Set the servo to 0 degrees
  delay(SHAKE_DELAY_MS);        // Wait for a second
}

