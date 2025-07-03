#include "Servo.h"

class DriveMotorModule {
public:
  DriveMotorModule();
  
  void begin();
  void update(int rightSensor, int rightMidSensor, int leftSensor, int leftMidSensor);

private:

  Servo myservoA, myservoB;
};