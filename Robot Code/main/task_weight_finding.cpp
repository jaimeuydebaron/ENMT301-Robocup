// when bottom sensor is triggered, stop motors and set weight detected to true
#include "drive_motor.h"
#include "sensor.h"
#include "task_weight_finding.h"
#include "Arduino.h"
#include "led.h"
#include "task_navigation.h"
#include "task_deposit.h"
/// some pesedo code below ( something like that)

void handleWeightDetected()
{
    if (diffSensorReading.bottomRightSensor - diffSensorReading.bottomLeftSensor >= 50){
        driveForwardLeft();
    } else if (diffSensorReading.bottomRightSensor - diffSensorReading.bottomLeftSensor <= 50) {
        driveForwardRight();
    } else {
        driveForward();
    }
}
