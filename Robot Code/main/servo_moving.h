#ifndef SERVO_MOVING_H
#define SERVO_MOVING_H

#include <Servo.h>

class SixtyKGServo {
public:
  void setupServoMoving();
  void loopServoMoving();

private:
  Servo myservoA;
  Servo myservoB;
  Servo myservoC;
  Servo myservoD;
};

#endif
