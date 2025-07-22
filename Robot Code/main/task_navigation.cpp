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
        if (!obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_FORWARD;
        } else if (obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_FORWARD_RIGHT;
        } else if (!obstacleLeft && obstacleRight) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else {
            currentDriveState = STATE_REVERSE;
        }
    } else if (obstacleMidLeft && !obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleMidLeft && obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
        } else if (obstacleLeft && !obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
        } else if (!obstacleLeft && obstacleRight) {
            currentDriveState = STATE_TURN_LEFT;
        } else {
            currentDriveState = STATE_REVERSE;
        }
    }
}

// Perform action based on the current navigation state
void handleObstacleNavigation() {
    updateObstacleState();
    switch (currentDriveState) {
        case STATE_FORWARD:
            driveForward();
            // Serial.print("\n DRIVE: FORWARD");
            // setGreen();
            break;
        case STATE_FORWARD_LEFT:
            driveForwardLeft();
            // Serial.print("\n DRIVE: FRONT LEFT");
            // setYellow();
            break;
        case STATE_FORWARD_RIGHT:
            driveForwardRight();
            // Serial.print("\n DRIVE: FRONT RIGHT");
            // setYellow();
            break;
        case STATE_TURN_LEFT:
            turnLeft();
            // Serial.print("\n DRIVE: LEFT");
            // setRed();
            break;
        case STATE_TURN_RIGHT:
            turnRight();
            // Serial.print("\n DRIVE: RIGHT");
            // setRed();
            break;
        case STATE_REVERSE:
            driveBackward();
            // Serial.print("\n DRIVE: BACK");
            break;
    }
}
