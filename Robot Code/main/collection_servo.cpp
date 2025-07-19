#include <Servo.h>
#include "collection_servo.h"

Servo collectionServo;

// NOTE: 1500 is open, i.e. our reset state, 3000 is the value at which it should pull in

#define SERVO_RESET 1500
#define SERVO_COLLECT 3000 // Needs to be calibrated

void collectionServoInit() {   
    collectionServo.attach(8);
    collectionServo.writeMicroseconds(SERVO_RESET);  // Set to reset position
}

void collectionServoCollect() {                            
    collectionServo.writeMicroseconds(SERVO_COLLECT);                              
} 

void collectionServoReset() {
    collectionServo.writeMicroseconds(SERVO_RESET);  
}