#include <Servo.h>
#include "collection_servo.h"
#include "led.h"

Servo collectionServo;

// NOTE: 800 is open, i.e. our reset state, 1800 is the value at which it should pull in

#define SERVO_RESET 0
#define SERVO_COLLECT 1400

void initCollectionServo() {   
  collectionServo.attach(33);
  collectionServo.writeMicroseconds(SERVO_RESET);  // Set to reset position
}

void collectionServoCollect() {                        
  collectionServo.writeMicroseconds(SERVO_COLLECT);          
} 

void collectionServoReset() {
  collectionServo.writeMicroseconds(SERVO_RESET);  
}

void collectionServoClose() {
    gateServo.writeMicroseconds(GATE_CLOSED);
}