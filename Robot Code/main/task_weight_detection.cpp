// when bottom sensor is triggered, stop motors and set weight detected to true
#include "task_weight_detection.h"
#include "task_weight_finding.h"
#include "task_navigation.h"
#include "task_deposit.h"

#include "Arduino.h"
#include "led.h"
#include "robot_state.h"
#include "drive_motor.h"
#include "sensor.h"

static const int kAlignDeadband = 50;

bool isWeightdetected() {
    static unsigned long conditionStartTime = 0;
    bool condition = ((weightInfo.weightLeft || weightInfo.weightRight) && (!weightInfo.rampLeft && !weightInfo.rampRight));

    if (condition) {
        if (conditionStartTime == 0) {
            conditionStartTime = millis();
        }
        if (millis() - conditionStartTime >= 1000) {
            return true;
        }
    } else {
        conditionStartTime = 0;
    }
    return false;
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

