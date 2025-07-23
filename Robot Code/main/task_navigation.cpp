#include "task_navigation.h"
#include "led.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"

NavigationState currentDriveState = STATE_FORWARD;

// Update the navigation state based on obstacle sensor info
void updateObstacleState() {
    bool obstacleLeft = obstacleInfo.obstacleLeft;
    bool obstacleRight = obstacleInfo.obstacleRight;
    bool obstacleMidLeft = obstacleInfo.obstacleMidLeft;
    bool obstacleMidRight = obstacleInfo.obstacleMidRight;
    
    resetLED();

    if (!obstacleMidLeft && !obstacleMidRight) {
        wallFollowing();
    } else if (obstacleMidLeft && !obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleMidLeft && obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        } else if (obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        } else if (!obstacleLeft && obstacleRight) {
            currentDriveState = STATE_TURN_LEFT;
            delay(500);
        } else {
            currentDriveState = STATE_REVERSE;
            delay(500);
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        }
    }
}

void wallFollowing() {
    if (obstacleInfo.obstacleRight){
        currentDriveState = STATE_FORWARD_LEFT;
    } else {
      if (sensorReading.leftSensor > 300) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else if (sensorReading.leftSensor < 400 && sensorReading.leftSensor > 300) {
            currentDriveState = STATE_FORWARD;
        } else if (sensorReading.leftSensor < 200) {
            currentDriveState = STATE_FORWARD_RIGHT;
        }
    }
} 

// Perform action based on the current navigation state
void handleObstacleNavigation() {
    updateObstacleState();
    switch (currentDriveState) {
        case STATE_FORWARD:
            driveForward();
            Serial.print("\n DRIVE: FORWARD");
            break;
        case STATE_FORWARD_LEFT:
            driveForwardLeft();
            Serial.print("\n DRIVE: FRONT LEFT");
            break;
        case STATE_FORWARD_RIGHT:
            driveForwardRight();
            Serial.print("\n DRIVE: FRONT RIGHT");
            break;
        case STATE_TURN_LEFT:
            turnLeft();
            Serial.print("\n DRIVE: LEFT");
            break;
        case STATE_TURN_RIGHT:
            turnRight();
            Serial.print("\n DRIVE: RIGHT");
            break;
        case STATE_REVERSE:
            driveBackward();
            Serial.print("\n DRIVE: BACK");
            break;
    }
}
