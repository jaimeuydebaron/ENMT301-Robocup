#include "task_weight_finding.h"

#include "drive_motor.h"
#include "sensor.h"
#include "Arduino.h"

/// some peseudo code below ( something like that)

void navToWeight()
{
    if ((weightSensorReading.bottomRightSensor - weightSensorReading.bottomLeftSensor) >= 50){
        Serial.print("left");
        driveForwardLeft();
    } else if ((weightSensorReading.bottomRightSensor - weightSensorReading.bottomLeftSensor) <= 50) {
        driveForwardRight();
        Serial.print("right");
    } else {
        driveForward();VZMN>F
    }
}
