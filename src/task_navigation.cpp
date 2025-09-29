#include "task_navigation.h"
#include "task_deposit.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"
#include "task_collection.h"

// ---------------------------
// Navigation state variables
// ---------------------------
NavigationState currentDriveState = STATE_FORWARD;

// Wall-following watchdog
unsigned long lastWallDetectedTime;
#define WATCHDOG_TIMEOUT 1500  

// Wall detection thresholds
#define WALL_DETECTION_UPPER_THRESHOLD 400
#define WALL_DETECTION_LOWER_THRESHOLD 100

// ---------------------------
// Timed turn system
// ---------------------------
unsigned long turnStartTime = 0;
unsigned long duration = 0;
bool isTurning = false;
#define STANDARD_TURN_TIME 500

// --- Forward watchdog after weight detection ---
unsigned long weightForwardStart = 0;
#define WEIGHT_FORWARD_TIMEOUT 3000  // 3 seconds


// ---------------------------
// Weight detection system
// ---------------------------
bool weightDetectedLeft = false;
bool weightDetectedRight = false;
bool inWeightMode = false;
#define WEIGHT_DETECTION_THRESHOLD 150  
#define WEIGHT_DISTANCE_UPPER_THRESHOLD 500
#define WEIGHT_DISTANCE_LOWER_THRESHOLD 200

// Weight override system
bool isWeightOverride = false;
unsigned long weightOverrideStart = 0;
unsigned long weightOverrideDuration = 0;
NavigationState weightDriveState = STATE_FORWARD;
bool usingWeightOverride = false;

// ---------------------------
// Init / Reset
// ---------------------------
void initNav() {
    lastWallDetectedTime = millis();
}

void resetNav() {
    currentDriveState = STATE_FORWARD;
    lastWallDetectedTime = millis();
    turnStartTime = 0;
    duration = 0;
    isTurning = false;
    isWeightOverride = false;
}

// ---------------------------
// Accessors for detection flags
// ---------------------------
bool getWeightDetectedLeft() {
    return weightDetectedLeft;
}   

bool getWeightDetectedRight() {
    return weightDetectedRight;
}

bool getUsingWeightOverride() {
    return usingWeightOverride;
}

NavigationState getCurrentDriveState() {
    return currentDriveState;
}

// ---------------------------
// Trigger weight override
// ---------------------------
void triggerWeightOverride(NavigationState direction, unsigned long durationMs) {
    isWeightOverride = true;
    weightOverrideStart = millis();
    weightOverrideDuration = durationMs;
    weightDriveState = direction;
}

// ---------------------------
// Update navigation state (wall + obstacle logic)
// ---------------------------
void updateNavigationState() {
    obstacle_info_t obstacleInfo = getObstacleInfo();
    weight_sensor_readings_t sensorReading = getWeightSensorReading();
    
    // --- Weight detection check ---
    weightDetectedRight = abs(sensorReading.topRightSensor - sensorReading.bottomRightSensor) > WEIGHT_DETECTION_THRESHOLD && 
                        sensorReading.bottomRightSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD && sensorReading.bottomRightSensor > WEIGHT_DISTANCE_LOWER_THRESHOLD;
    weightDetectedLeft = abs(sensorReading.topLeftSensor  - sensorReading.bottomLeftSensor)  > WEIGHT_DETECTION_THRESHOLD &&
                        sensorReading.bottomLeftSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD && sensorReading.bottomLeftSensor > WEIGHT_DISTANCE_LOWER_THRESHOLD;

    if (weightDetectedLeft || weightDetectedRight) {
        Serial.print("\n WEIGHT DETECTED: TRUE");
        if (weightDetectedLeft) {
            triggerWeightOverride(STATE_TURN_LEFT, 400);
        } else if (weightDetectedRight) {
            triggerWeightOverride(STATE_TURN_RIGHT, 400);
        }
        inWeightMode = true;
        return; // Skip wall/obstacle logic
    } else {
        Serial.print("\n WEIGHT DETECTED: FALSE");
    }

    // --- Wall following logic ---
    if (returnBaseCount % 2 == 0) {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingLeft();
        } else {
            obstacleAvoidanceLeft();
        }
    } else {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingRight();
        } else {
            obstacleAvoidanceRight();
        }
    }
}

// ---------------------------
// Obstacle Avoidance - Left
// ---------------------------
void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_RIGHT, STANDARD_TURN_TIME);
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleRight) {
            performTurn(STATE_TURN_RIGHT, STANDARD_TURN_TIME);
        } else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) {
            performTurn(STATE_TURN_LEFT, STANDARD_TURN_TIME);
        } else {
            performTurn(STATE_TURN_RIGHT, STANDARD_TURN_TIME);
        }
    }
}

// ---------------------------
// Wall Following - Left
// ---------------------------
void wallFollowingLeft() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        performTurn(STATE_TURN_LEFT, 600);
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleRight) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else {
            if (sensorReading.leftSensor > WALL_DETECTION_UPPER_THRESHOLD) {
                currentDriveState = STATE_FORWARD_LEFT;
            } else if (sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD && 
                       sensorReading.leftSensor > WALL_DETECTION_LOWER_THRESHOLD) {
                currentDriveState = STATE_FORWARD;
            } else if (sensorReading.leftSensor < WALL_DETECTION_LOWER_THRESHOLD) {
                currentDriveState = STATE_FORWARD_RIGHT;
            }
        }
    }
}

// ---------------------------
// Obstacle Avoidance - Right
// ---------------------------
void obstacleAvoidanceRight() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_LEFT;
    } else {
        if (!obstacleInfo.obstacleLeft) {
            performTurn(STATE_TURN_LEFT, STANDARD_TURN_TIME);
        } else if (!obstacleInfo.obstacleRight && obstacleInfo.obstacleLeft) {
            performTurn(STATE_TURN_RIGHT, STANDARD_TURN_TIME);
        } else {
            performTurn(STATE_TURN_LEFT, STANDARD_TURN_TIME);
        }
    }
}

// ---------------------------
// Wall Following - Right
// ---------------------------
void wallFollowingRight() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD 
        || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis();
    }

    if (millis() - lastWallDetectedTime >= WATCHDOG_TIMEOUT) {
        performTurn(STATE_TURN_RIGHT, 600);
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleLeft) {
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

// ---------------------------
// Perform a timed turn
// ---------------------------
void performTurn(NavigationState direction, unsigned long durationMs) {
    if (!isTurning) {
        turnStartTime = millis();
        currentDriveState = direction;
        duration = durationMs;
        isTurning = true;
    } else {
        if (millis() - turnStartTime >= durationMs) {
            isTurning = false;
        }
    }
}

// ---------------------------
// Handle Navigation
// ---------------------------
void handleNavigation() {
    // --- Priority 0: Weight override (small initial turn) ---
    if (isWeightOverride) {
        usingWeightOverride = true;
        if (millis() - weightOverrideStart >= weightOverrideDuration) {
            isWeightOverride = false;
        } else {
            currentDriveState = weightDriveState;
        }
    }

    // --- Priority 1: Weight mode driving ---
    else if (inWeightMode) {
        bool weightCollected = getWeightCollectedFlag();
        if (weightCollected || (!weightDetectedLeft && !weightDetectedRight)) {
            inWeightMode = false;
            resetNav(); // back to normal
        } else {
            usingWeightOverride = true;

            if (currentDriveState != STATE_FORWARD) {
                currentDriveState = STATE_FORWARD;
                weightForwardStart = millis();  // Start watchdog when we first enter forward
            }

            // --- Check timeout ---
            if (millis() - weightForwardStart >= WEIGHT_FORWARD_TIMEOUT) {
                Serial.println("⚠️ Forward watchdog timeout — exiting weight mode");
                inWeightMode = false;
                resetNav();  // Force back to normal navigation
            }
        }
    }   

    // --- Priority 2: Timed turn ---
    else if (isTurning) {
        usingWeightOverride = false;
        performTurn(currentDriveState, duration);
    }

    // --- Priority 3: Normal navigation ---
    else {
        usingWeightOverride = false;
        updateNavigationState();
    }

    // --- Motor control always runs ---
    switch (currentDriveState) {
        case STATE_FORWARD:        driveForward(); break;
        case STATE_FORWARD_LEFT:   driveForwardLeft(); break;
        case STATE_FORWARD_RIGHT:  driveForwardRight(); break;
        case STATE_TURN_LEFT:      turnLeft(); break;
        case STATE_TURN_RIGHT:     turnRight(); break;
        case STATE_REVERSE:        driveBackward(); break;
    }
}

