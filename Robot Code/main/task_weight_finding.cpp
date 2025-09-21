#include "drive_motor.h"
#include "task_navigation.h"
#include "task_deposit.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"

void driveToWeight()
{
    if (diffSensorReading.bottomRightSensor - diffSensorReading.bottomLeftSensor >= 50){
        driveForwardLeft();
    } else if (diffSensorReading.bottomRightSensor - diffSensorReading.bottomLeftSensor <= 50) {
        driveForwardRight();
    } else {
        driveForward();
    }
}