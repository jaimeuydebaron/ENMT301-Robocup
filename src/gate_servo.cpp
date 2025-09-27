#include <Servo.h>
#include "gate_servo.h"

Servo gateServo;

#define GATE_OPEN 800//position
#define GATE_CLOSED 1750//position 

void gateServoInit() {
    gateServo.attach(32); 
    gateServo.writeMicroseconds(GATE_CLOSED);
}

void gateServoOpen() {
   gateServo.writeMicroseconds(GATE_OPEN);
}

void gateServoReset() {
    gateServo.writeMicroseconds(GATE_CLOSED);
}