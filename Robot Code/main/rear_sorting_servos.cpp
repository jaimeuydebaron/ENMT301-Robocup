#include <Servo.h>

#include "rear_sorting_servos.h"

Servo rearSortingArmServo;

#define REAR_SORTING_ARM_SERVO_DEFAULT_POSITION 1200
#define REAR_SORTING_ARM_SERVO_STORE_POSITION 1800
#define REAR_SORTING_ARM_SERVO_WASTE_POSITION 1000

void initRearSortingServos() {
  rearSortingArmServo.attach(7);
  rearSortingArmServo.writeMicroseconds(REAR_SORTING_ARM_SERVO_DEFAULT_POSITION);
}

void rearSortingArmServoStore() {
  rearSortingArmServo.writeMicroseconds(REAR_SORTING_ARM_SERVO_STORE_POSITION);
}

void rearSortingArmServoWaste() {
  rearSortingArmServo.writeMicroseconds(REAR_SORTING_ARM_SERVO_WASTE_POSITION);
}  

void rearSortingArmServoReset() {
  rearSortingArmServo.writeMicroseconds(REAR_SORTING_ARM_SERVO_DEFAULT_POSITION);
}
