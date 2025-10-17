
//main file
#include "sensor.h"
#include "servo_moving.h"
#include "drive_motor.h"

SixtyKGServo ServoSystem;


void setup() {
  // put your setup code here, to run once:
  initVL53Module();
  initDriveMotor();
}

void loop() {
  // put your main code here, to run repeatedly:
  VL53ModuleUpdate();
  driveForwardRight();
}
