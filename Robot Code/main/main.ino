
//main file
#include "VL53Module.h"
#include "servo_moving.h"

VL53Module vl53;
SixtyKGServo ServoSystem;


void setup() {
  // put your setup code here, to run once:
  vl53.begin();
  //ServoSystem.setupServoMoving();
}

void loop() {
  // put your main code here, to run repeatedly:
  vl53.update();
  //ServoSystem.loopServoMoving();

}
