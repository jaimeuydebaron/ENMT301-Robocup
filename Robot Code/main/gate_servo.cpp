#include <Servo.h>
#include "gate_servo.h"

Servo gateServo;

#define GATE_OPEN 200//position
#define GATE_CLOSED 2300//position 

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