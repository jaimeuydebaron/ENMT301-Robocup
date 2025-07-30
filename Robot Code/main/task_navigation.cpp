#include "task_navigation.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"

NavigationState currentDriveState = STATE_FORWARD;

unsigned long lastWallDetectedTime;

#define WATCHDOG_TIMEOUT 2500 // 2.5 seconds
// void(* softReset) (void) = 0;
void initNav() {
  lastWallDetectedTime = millis();
}


// Update the navigation state based on obstacle sensor info
void updateObstacleState() {
    // resetLED();
    if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        wallFollowingRight();
    } else {
        obstacleAvoidanceRight();
    } 
    Serial.print("\nWALL SENSING: TRUE");
}

void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleLeft && !obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        } else if (obstacleInfo.obstacleLeft && !obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        } else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_LEFT;
            delay(500);
        } else {
            currentDriveState = STATE_TURN_RIGHT;
            delay(800);
        }
    }
}

void wallFollowingLeft() {
    if (sensorReading.leftMidSensor < 500 || sensorReading.rightMidSensor < 500 || sensorReading.leftSensor < 500 || sensorReading.rightSensor < 500) {
      lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        currentDriveState = STATE_TURN_LEFT;
        Serial.print("\nWALL SENSING: FALSE");
        turnLeft();
        delay(400);
        lastWallDetectedTime = millis();
        return;
    }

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

void obstacleAvoidanceRight() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleLeft && !obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_LEFT;
            delay(500);
        } else if (obstacleInfo.obstacleLeft && !obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_RIGHT;
            delay(500);
        } else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) {
            currentDriveState = STATE_TURN_LEFT;
            delay(500);
        } else {
            currentDriveState = STATE_TURN_LEFT;
            delay(800);
        }
    }
}

void wallFollowingRight() {
    if (sensorReading.leftMidSensor < 500 || sensorReading.rightMidSensor < 500 || sensorReading.leftSensor < 500 || sensorReading.rightSensor < 500) {
        lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        currentDriveState = STATE_TURN_RIGHT;
        Serial.print("\nWALL SENSING: FALSE");
        turnRight();
        delay(400);
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleLeft){
            currentDriveState = STATE_FORWARD_RIGHT;
        } else {
            if (sensorReading.rightSensor > 500) {
                currentDriveState = STATE_FORWARD_RIGHT;
                } else if (sensorReading.rightSensor < 500 && sensorReading.rightSensor > 400) {
                    currentDriveState = STATE_FORWARD;
                } else if (sensorReading.rightSensor < 400) {
                    currentDriveState = STATE_FORWARD_LEFT;
                }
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
