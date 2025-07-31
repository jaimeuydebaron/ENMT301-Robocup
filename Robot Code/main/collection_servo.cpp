#include <Servo.h>
#include "collection_servo.h"
#include "led.h"

Servo collectionServo;

// NOTE: 800 is open, i.e. our reset state, 1800 is the value at which it should pull in

#define SERVO_RESET 800
#define SERVO_COLLECT 1800 // Needs to be calibrated

void collectionServoInit() {   
    collectionServo.attach(33);
    collectionServo.writeMicroseconds(SERVO_RESET);  // Set to reset position
}

void collectionServoCollect() {
  setRed();                            
  collectionServo.writeMicroseconds(SERVO_COLLECT);
               
} 

void collectionServoReset() {
    collectionServo.writeMicroseconds(SERVO_RESET);  
}