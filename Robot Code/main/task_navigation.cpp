#include "task_navigation.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"

NavigationState currentDriveState = STATE_FORWARD;

unsigned long lastWallDetectedTime;

#define WATCHDOG_TIMEOUT 2500 // 2.5 seconds

#define WALL_DETECTION_UPPER_THRESHOLD 500
#define WALL_DETECTION_LOWER_THRESHOLD 400

unsigned long turnStartTime = 0;
unsigned long duration = 0;
bool isTurning = false;


void initNav() {
  lastWallDetectedTime = millis();
}

void resetNav() {
    currentDriveState = STATE_FORWARD;
    lastWallDetectedTime = millis();
    turnStartTime = 0;
    duration = 0;
    isTurning = false;
}

// Update the navigation state based on obstacle sensor info
void updateObstacleState() {
    // resetLED();
    if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        wallFollowingLeft();
    } else {
        obstacleAvoidanceLeft();
    } 
    // Serial.print("\nWALL SENSING: TRUE");
}

void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_RIGHT, 500);
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleRight) {
            performTurn(STATE_TURN_RIGHT, 500);
        } else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) {
            performTurn(STATE_TURN_LEFT, 500);
        } else {
            performTurn(STATE_TURN_RIGHT, 800);
        }
    }
}


void wallFollowingLeft() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
      lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        // Serial.print("\nWALL SENSING: FALSE");
        performTurn(STATE_TURN_LEFT, 500);
        lastWallDetectedTime = millis();
    }
    else {
        if (obstacleInfo.obstacleRight) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else {
            if (sensorReading.leftSensor > WALL_DETECTION_UPPER_THRESHOLD) {
                currentDriveState = STATE_FORWARD_LEFT;
                } else if (sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD && sensorReading.leftSensor > WALL_DETECTION_LOWER_THRESHOLD) {
                    currentDriveState = STATE_FORWARD;
                } else if (sensorReading.leftSensor < 400) {
                    currentDriveState = STATE_FORWARD_RIGHT;
                }
        }
    }
} 

void obstacleAvoidanceRight() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleLeft) {
            performTurn(STATE_TURN_LEFT, 500);
        } else if (!obstacleInfo.obstacleRight && obstacleInfo.obstacleLeft) {
            performTurn(STATE_TURN_RIGHT, 500);
        } else {
            performTurn(STATE_TURN_LEFT, 800);
        }
    }
}

void wallFollowingRight() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        currentDriveState = STATE_TURN_RIGHT;
        // Serial.print("\nWALL SENSING: FALSE");
        performTurn(STATE_TURN_RIGHT, 400);
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleLeft){
            currentDriveState = STATE_FORWARD_RIGHT;
        } else {
            if (sensorReading.rightSensor > WALL_DETECTION_UPPER_THRESHOLD) {
            currentDriveState = STATE_FORWARD_RIGHT;
            } else if (sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD  
                && sensorReading.rightSensor > WALL_DETECTION_LOWER_THRESHOLD) {
                currentDriveState = STATE_FORWARD; 
            } else if (sensorReading.rightSensor < WALL_DETECTION_LOWER_THRESHOLD) {
                currentDriveState = STATE_FORWARD_LEFT;
            }
        }
    }
} 

// Perform Turn without using 
void performTurn(NavigationState direction, unsigned long durationMs) {
    if (!isTurning) {
        turnStartTime = millis();
        currentDriveState = direction;
        duration = durationMs;
        isTurning = true;
    } else if (millis() - turnStartTime >= durationMs) {
        isTurning = false;  // Done turning  
    }
}

// Perform action based on the current navigation state
void handleObstacleNavigation() {
    if (isTurning) {
        // Continue turn until timeout finishes
      performTurn(currentDriveState, (turnStartTime + duration) - millis());  // duration doesn't matter here
    } else {
        updateObstacleState(); // Only update if not turning
    }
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
