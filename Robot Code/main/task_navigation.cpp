#include "task_navigation.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"

NavigationState currentDriveState = STATE_FORWARD;

unsigned long lastWallDetectedTime;
const unsigned long watchdogTimeout = 3000; 
// void(* softReset) (void) = 0;
void initNav() {
  lastWallDetectedTime = millis();
}


// Update the navigation state based on obstacle sensor info
void updateObstacleState() {
    bool obstacleLeft = obstacleInfo.obstacleLeft;
    bool obstacleRight = obstacleInfo.obstacleRight;
    bool obstacleMidLeft = obstacleInfo.obstacleMidLeft;
    bool obstacleMidRight = obstacleInfo.obstacleMidRight;
    
    resetLED();

    if (sensorReading.leftMidSensor < 500 || sensorReading.rightMidSensor < 500 || sensorReading.leftSensor < 500 || sensorReading.rightSensor < 500) {
      lastWallDetectedTime = millis();
    }

    if(millis() - lastWallDetectedTime >= watchdogTimeout) {
        currentDriveState = STATE_TURN_LEFT;
        Serial.print("\nWALL SENSING: FALSE");
        turnLeft();
        delay(400);
        lastWallDetectedTime = millis();
        return;
    }

    if (!obstacleMidLeft && !obstacleMidRight) {
        wallFollowingrRight();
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
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        }
    }
    Serial.print("\nWALL SENSING: TRUE");
}

void WallFollowingLeft() {
    if (obstacleInfo.obstacleRight){
        currentDriveState = STATE_FORWARD_LEFT;
    } else {
      if (sensorReading.leftSensor > 500) {
        currentDriveState = STATE_FORWARD_LEFT;
        } else if (sensorReading.leftSensor < 500 && sensorReading.leftSensor > 400) {
            currentDriveState = STATE_FORWARD;
        } else if (sensorReading.leftSensor < 400) {
            currentDriveState = STATE_FORWARD_RIGHT;
        }
    }
} 

void WallFollowingRight() {
    if (obstacleInfo.obstacleLeft){
        currentDriveState = STATE_FORWARD_RIGHT;
    } else {
      if (sensorReading.leftSensor > 500) {
        currentDriveState = STATE_FORWARD_RIGHT;
        } else if (sensorReading.leftSensor < 500 && sensorReading.leftSensor > 400) {
            currentDriveState = STATE_FORWARD;
        } else if (sensorReading.leftSensor < 400) {
            currentDriveState = STATE_FORWARD_LEFT;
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
