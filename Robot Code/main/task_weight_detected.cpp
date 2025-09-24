//// when bottom sensor is triggered, stop motors and set weight detected to true
#include "drive_motor.h"
#include "sensor.h"
#include "task_ramp.h"
#include "Arduino.h"
#include "task_weight_detected.h"
#include "led.h"
#include "task_navigation.h"
#include "task_deposit.h"
#include "task_search.h"

/// some pesedo code below ( something like that)

void handleWeightDetected() {
    if (!obstacleInfo.obstacleRight && !obstacleInfo.obstacleMidRight && !obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleLeft) {
        if (weightInfo.weightLeft || weightInfo.weightRight) {
            resetNav();
            resetSearch();
            driveBackward();
            delay(1000);
            turnRight();
            delay(1000);
            stopMotors();
            weightSensor = 1;
            delay(500); 
            stopMotors();
            currentDriveState = STATE_DEPOSIT;
        }
    }
}