// when bottom sensor is triggered, stop motors and set weight detected to true
#include "drive_motor.h"
#include "sensor.h"
#include "task_weight_finding.h"
#include "Arduino.h"
#include "led.h"
#include "task_navigation.h"
#include "task_deposit.h"
#include "robot_state.h"

static const int kAlignDeadband = 50;

bool isWeightdetected() {
    return ((weightInfo.weightLeft || weightInfo.weightRight) && (!weightInfo.rampLeft || !weightInfo.rampRight));
}

bool isAlignedOnWeight() {
    const int diff = (int)weightSensorReading.bottomrightWeightSensor
                   - (int)weightSensorReading.bottomleftWeightSensor;
    return abs(diff) <= kAlignDeadband;
}


void handleWeightDetected() {
    const int diff = (int)weightSensorReading.bottomrightWeightSensor
                   - (int)weightSensorReading.bottomleftWeightSensor;

    if (diff > kAlignDeadband) {
        
        driveForwardLeft();
    } else if (diff < -kAlignDeadband) {
        driveForwardRight();
    } else {
        Serial.println("Aligned on weight → WEIGHT_DETECTED");
        currentState = STATE_DRIVE;
    }
}

