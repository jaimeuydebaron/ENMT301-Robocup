#include "Arduino.h"
#include "servo_moving.h"

void SixtyKGServo::setupServoMoving() {
  myservoA.attach(7);  // attach servo A to pin 7
  myservoB.attach(8);  // attach servo B to pin 8
}

void SixtyKGServo::loopServoMoving() {
  myservoA.writeMicroseconds(1000); // full speed backward
  myservoB.writeMicroseconds(1000);
  delay(5000);

  myservoA.writeMicroseconds(2000); // full speed forward
  myservoB.writeMicroseconds(2000);
  delay(5000);
}

