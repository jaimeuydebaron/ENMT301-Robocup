#include "task_navigation.h"
#include "task_deposit.h"
#include "drive_motor.h"
#include "sensor.h"
#include "task_collection.h"
#include "imu.h"
#include "Arduino.h"

// ---------------------------
// Navigation state variables
// ---------------------------
drive_state_t currentDriveState = STATE_FORWARD;
extern obstacle_info_t obstacleInfo;
extern weight_sensor_readings_t weightSensorReading;
extern sensor_readings_t sensorReading;
navigation_state_t currentNavigationState = STATE_WALL_FOLLOW_LEFT;

// Wall-following watchdog
unsigned long lastWallDetectedTime;
#define NO_WALL_TIMEOUT 1000 // Timeout if no wall detected

// Wall detection thresholds
#define WALL_DETECTION_UPPER_THRESHOLD 400
#define WALL_DETECTION_LOWER_THRESHOLD 300

// Timed turn system
unsigned long turnStartTime = 0;
unsigned long duration = 0;
bool isTurning = false;
#define STANDARD_TURN_TIME 500
#define SHORT_TURN_TIME 200
#define LONG_TURN_TIME 600
#define SUPA_LONG_TURN_TIME 1000
#define TURN_AROUND_TIME 2000

// Forward watchdog after weight detection
unsigned long weightForwardStart = 0;
#define WEIGHT_FORWARD_TIMEOUT 2500 // Forward timeout after weight detected

// Weight detection system
bool weightDetectedLeft = false;
bool weightDetectedRight = false;
bool inWeightMode = false;
#define WEIGHT_DETECTION_THRESHOLD 150 // Minimum difference to detect weight
#define WEIGHT_DISTANCE_UPPER_THRESHOLD 300
#define WEIGHT_DISTANCE_LOWER_THRESHOLD 30

// Weight override system
bool isWeightOverride = false;
unsigned long weightOverrideStart = 0;
unsigned long weightOverrideDuration = 0;
drive_state_t weightDriveState = STATE_FORWARD;
bool usingWeightOverride = false;

// Weight detection confirmation system
unsigned long weightDetectionStart = 0;
bool weightDetectionActive = false;
#define WEIGHT_CONFIRMATION_TIME 0 // ms robot must continuously detect weight

// Obstacle avoidance or wall following mode flags
bool obstacleAvoidanceMode = false;
bool wallFollowingMode = false;

// Add new infinite loop prevention system
unsigned long lastTurnTime = 0;
unsigned long turnCount = 0;
#define INFINITE_LOOP_TIMEOUT 10000 // 5 seconds of repeated turning
#define MAX_TURNS_IN_PERIOD 3 // Max turns allowed in the timeout period

// Add digital input pin definition
#define NAVIGATION_SWITCH_PIN 14 // Change to your desired pin number

// Add navigation preference variable
bool useLeftWallFollowing = true; // Default preference
bool initialNavigationSet = false; // Track if initial navigation has been determined

// Max weight count system
int weightCollectedCount; // Assume this exists in task_collection.cpp
#define MAX_WEIGHT_COUNT 2 // Maximum weights before turning around
bool maxWeightTurnAroundExecuted = false; // Latch to ensure only one turn around
bool returningToBaseAfterMaxWeight = false;

// IMU watchdog system
unsigned long lastIMUCheckTime = 0;
float lastAcceleration = 0;
bool imuWatchdogTriggered = false;
#define IMU_CHECK_INTERVAL 100 // Check IMU every 500ms
#define IMU_ACCELERATION_THRESHOLD 1.00 // Minimum acceleration threshold (m/s²)
#define IMU_WATCHDOG_TIMEOUT 10000 // Time before triggering watchdog (ms)
unsigned long lowAccelerationStart = 0;
bool lowAccelerationDetected = false;

// ---------------------------
// Initialize navigation
// ---------------------------
void initNav() {
    lastWallDetectedTime = millis(); // Set initial wall detection timestamp
    // Setup digital input pin
    pinMode(NAVIGATION_SWITCH_PIN, INPUT_PULLUP);
    
    // Read initial navigation preference from digital input
    // LOW = use left wall following, HIGH = use right wall following
    useLeftWallFollowing = (digitalRead(NAVIGATION_SWITCH_PIN) == LOW);
    initialNavigationSet = false; // Reset on init
}

// ---------------------------
// Reset navigation state
// ---------------------------
void resetNav() {
    currentDriveState = STATE_FORWARD;
    lastWallDetectedTime = millis();
    turnStartTime = 0;
    duration = 0;
    isTurning = false;
    isWeightOverride = false;
    usingWeightOverride = false;
    inWeightMode = false;
    // Reset infinite loop prevention
    lastTurnTime = 0;
    turnCount = 0;
    // Don't reset initialNavigationSet here - keep the preference
}

// ---------------------------
// Reset max weight system when reaching home base
// ---------------------------
void resetMaxWeightSystem() {
    maxWeightTurnAroundExecuted = false;
    returningToBaseAfterMaxWeight = false;
    Serial2.println("Max weight system reset - ready for new cycle");
}

// ---------------------------
// Accessors
// ---------------------------
bool getWeightDetectedLeft() { return weightDetectedLeft; }
bool getWeightDetectedRight() { return weightDetectedRight; }
bool getUsingWeightOverride() { return usingWeightOverride; }
bool getInWeightMode() { return inWeightMode; }
bool getObstacleAvoidanceMode() { return obstacleAvoidanceMode; }
bool getWallFollowingMode() { return wallFollowingMode; }
navigation_state_t getCurrentNavigationState() { return currentNavigationState; }
drive_state_t getCurrentDriveState() { return currentDriveState; }
int getTurnCount() { return turnCount; }
bool getMaxWeightTurnAroundExecuted() { return maxWeightTurnAroundExecuted; }
bool getReturningToBaseAfterMaxWeight() { return returningToBaseAfterMaxWeight; }
bool getIMUWatchdogTriggered() { return imuWatchdogTriggered; }

// ---------------------------
// Weight override trigger
// ---------------------------
void triggerWeightOverride(drive_state_t direction, unsigned long durationMs) {
    isWeightOverride = true;
    weightOverrideStart = millis();
    weightOverrideDuration = durationMs;
    weightDriveState = direction;
}

// ---------------------------
// Update navigation state
// ---------------------------
void updateNavigationState() {

    // Read sensors
    obstacleInfo = getObstacleInfo();
    weightSensorReading = getWeightSensorReading();
    sensorReading = getSensorReading();

    // ---------------------------
    // IMU Watchdog Check
    // ---------------------------
    if (millis() - lastIMUCheckTime >= IMU_CHECK_INTERVAL) {
        float currentAcceleration = getAccelerationMagnitude();
        
        if (currentAcceleration < IMU_ACCELERATION_THRESHOLD) {
            if (!lowAccelerationDetected) {
                lowAccelerationDetected = true;
                lowAccelerationStart = millis();
            } else if (millis() - lowAccelerationStart >= IMU_WATCHDOG_TIMEOUT) {
                // Trigger IMU watchdog - robot seems stuck
                imuWatchdogTriggered = true;
                performTurn(STATE_REVERSE, SUPA_LONG_TURN_TIME); // Reverse and turn
                currentNavigationState = STATE_UNSTUCKING;
                Serial2.println("IMU Watchdog triggered - turning around");
                lowAccelerationDetected = false; // Reset
                return; // Skip normal navigation this cycle
            }
        } else {
            lowAccelerationDetected = false; // Reset if acceleration is normal
            imuWatchdogTriggered = false;
        }
        
        lastIMUCheckTime = millis();
        lastAcceleration = currentAcceleration;
    }

    // ---------------------------
    // Max Weight Count Check (with latch)
    // ---------------------------
    weightCollectedCount = getWeightCollectedCount(); // Get current weight count
    if (weightCollectedCount >= MAX_WEIGHT_COUNT && !maxWeightTurnAroundExecuted) {
        maxWeightTurnAroundExecuted = true; // Set latch - prevents multiple turn arounds
        returningToBaseAfterMaxWeight = true;
        // Flip navigation preference
        useLeftWallFollowing = !useLeftWallFollowing;
        performTurn(STATE_FULL_FORWARD, TURN_AROUND_TIME); // Turn around 180 degrees
        Serial2.println("Max weight reached - executing one-time turn around");
        currentNavigationState = STATE_RETURNING_TO_BASE;
        return;
    }

    // ---------------------------
    // Weight detection
    // ---------------------------
    if (abs(weightSensorReading.topRightSensor - weightSensorReading.bottomRightSensor) > WEIGHT_DETECTION_THRESHOLD &&
        weightSensorReading.bottomRightSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD && 
        weightSensorReading.bottomRightSensor > WEIGHT_DISTANCE_LOWER_THRESHOLD) {
        weightDetectedRight = true;
        currentNavigationState = STATE_WEIGHT_OVERRIDE_RIGHT;
    } else {
        weightDetectedRight = false;
    }

    if (abs(weightSensorReading.topLeftSensor - weightSensorReading.bottomLeftSensor) > WEIGHT_DETECTION_THRESHOLD &&
        weightSensorReading.bottomLeftSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD &&
        weightSensorReading.bottomLeftSensor > WEIGHT_DISTANCE_LOWER_THRESHOLD) {
        weightDetectedLeft = true;
        currentNavigationState = STATE_WEIGHT_OVERRIDE_LEFT;
    } else {
        weightDetectedLeft = false;
    }

    // Weight confirmation timer
    if (weightDetectedLeft || weightDetectedRight) {
        if (!weightDetectionActive) {
            weightDetectionActive = true;
            weightDetectionStart = millis();
        }

        if (millis() - weightDetectionStart >= WEIGHT_CONFIRMATION_TIME) {

            if (weightDetectedLeft) {
                triggerWeightOverride(STATE_TURN_LEFT, SUPA_LONG_TURN_TIME);
                currentNavigationState = STATE_WEIGHT_OVERRIDE_LEFT;
            } else if (weightDetectedRight) {
                triggerWeightOverride(STATE_TURN_RIGHT, SUPA_LONG_TURN_TIME);
                currentNavigationState = STATE_WEIGHT_OVERRIDE_RIGHT;
            }

            inWeightMode = true;
            return; // Skip normal navigation while handling weight
        }
    } else {
        weightDetectionActive = false; // Reset if no weight
    }
    
    // ---------------------------
    // Dynamic navigation based on digital input and return count
    // ---------------------------
    bool shouldUseLeft;
    
    // Set initial navigation preference once
    if (!initialNavigationSet) {
        useLeftWallFollowing = (digitalRead(NAVIGATION_SWITCH_PIN) == LOW);
        initialNavigationSet = true;
    }
    
    if (useLeftWallFollowing) {
        // Normal preference: left on even, right on odd
        shouldUseLeft = (returnBaseCount % 2 == 0);
    } else {
        // Reversed preference: right on even, left on odd
        shouldUseLeft = (returnBaseCount % 2 != 0);
    }

    if (shouldUseLeft) {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingLeft();
            currentNavigationState = STATE_WALL_FOLLOW_LEFT;
            wallFollowingMode = true;
            obstacleAvoidanceMode = false;
        } else {
            obstacleAvoidanceLeft();
            currentNavigationState = STATE_OBSTACLE_AVOIDANCE_LEFT;
            wallFollowingMode = false;
            obstacleAvoidanceMode = true;
        }
    } else {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingRight();
            currentNavigationState = STATE_WALL_FOLLOW_RIGHT;
            wallFollowingMode = true;
            obstacleAvoidanceMode = false;
        } else {
            obstacleAvoidanceRight();
            currentNavigationState = STATE_OBSTACLE_AVOIDANCE_RIGHT;
            wallFollowingMode = false;
            obstacleAvoidanceMode = true;
        }
    }
}

// ---------------------------
// Wall following left
// ---------------------------
void wallFollowingLeft() {
    bool wallDetected = false;
    
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis();
        wallDetected = true;
    }

    if (!wallDetected && (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT)) {
        // Check for infinite loop prevention
        unsigned long currentTime = millis();
        
        // Reset turn count if enough time has passed
        if (currentTime - lastTurnTime > INFINITE_LOOP_TIMEOUT) {
            turnCount = 0;
        }
        
        // If we've turned too many times recently, do a 180-degree turn instead
        if (turnCount >= MAX_TURNS_IN_PERIOD) {
            currentNavigationState = STATE_CORRECTION;
            performTurn(STATE_FULL_FORWARD, TURN_AROUND_TIME);
            turnCount = 0; // Reset counter after big turn
            lastTurnTime = currentTime;
        } else {
            performTurn(STATE_TURN_LEFT, LONG_TURN_TIME);
            turnCount++;
            lastTurnTime = currentTime;
        }
        
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleRight) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else if (sensorReading.leftSensor > WALL_DETECTION_UPPER_THRESHOLD) {
            currentDriveState = STATE_FORWARD_LEFT;
        } else if (sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD &&
                   sensorReading.leftSensor > WALL_DETECTION_LOWER_THRESHOLD) {
            currentDriveState = STATE_FORWARD;
        } else if (sensorReading.leftSensor < WALL_DETECTION_LOWER_THRESHOLD) {
            currentDriveState = STATE_FORWARD_RIGHT;
        }
    }
}

// ---------------------------
// Wall following right
// ---------------------------
void wallFollowingRight() {
    bool wallDetected = false;
    
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis();
        wallDetected = true;
    }

    if (!wallDetected && (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT)) {
        // Check for infinite loop prevention
        unsigned long currentTime = millis();
        
        // Reset turn count if enough time has passed
        if (currentTime - lastTurnTime > INFINITE_LOOP_TIMEOUT) {
            turnCount = 0;
        }
        
        // If we've turned too many times recently, do a 180-degree turn instead
        if (turnCount >= MAX_TURNS_IN_PERIOD) {
            currentNavigationState = STATE_CORRECTION;
            performTurn(STATE_FULL_FORWARD, TURN_AROUND_TIME);
            turnCount = 0; // Reset counter after big turn
            lastTurnTime = currentTime;
        } else {
            performTurn(STATE_TURN_RIGHT, LONG_TURN_TIME);
            turnCount++;
            lastTurnTime = currentTime;
        }
        
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleLeft) {
            currentDriveState = STATE_FORWARD_RIGHT;
        } else if (sensorReading.rightSensor > WALL_DETECTION_UPPER_THRESHOLD) {
            currentDriveState = STATE_FORWARD_RIGHT;
        } else if (sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD &&
                   sensorReading.rightSensor > WALL_DETECTION_LOWER_THRESHOLD) {
            currentDriveState = STATE_FORWARD;
        } else if (sensorReading.rightSensor < WALL_DETECTION_LOWER_THRESHOLD) {
            currentDriveState = STATE_FORWARD_LEFT;
        }
    }
}

// ---------------------------
// Obstacle avoidance left
// ---------------------------
void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleRight) {
        performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) {
        performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    } else {
        performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    }
}

// ---------------------------
// Obstacle avoidance right
// ---------------------------
void obstacleAvoidanceRight() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) {
        performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleLeft) {
        performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    } else if (!obstacleInfo.obstacleRight && obstacleInfo.obstacleLeft) {
        performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    } else {
        performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    }
}

// ---------------------------
// Perform timed turn
// ---------------------------
void performTurn(drive_state_t direction, unsigned long durationMs) {
    if (!isTurning) {
        turnStartTime = millis();
        currentDriveState = direction;
        duration = durationMs;
        isTurning = true;
    } else {
        if (millis() - turnStartTime >= duration) {
            isTurning = false; // End turn
        }
    }
}

// ---------------------------
// Handle navigation and motors
// ---------------------------
void handleNavigation() {
    // --- Priority 0: Weight override ---
    if (isWeightOverride) {
        usingWeightOverride = true;
        if (millis() - weightOverrideStart >= weightOverrideDuration) {
            isWeightOverride = false;
        } else {
            currentDriveState = weightDriveState;
        }
    }

    // --- Priority 1: Weight mode ---
    else if (inWeightMode) {
        bool weightCollected = getWeightCollectedFlag();

        if (weightCollected || (!weightDetectedLeft && !weightDetectedRight)) {
            inWeightMode = false;
            resetNav();
        } else {
            usingWeightOverride = true;

            if (currentDriveState != STATE_FORWARD) {
                currentDriveState = STATE_FORWARD;
                weightForwardStart = millis();
            }

            if (millis() - weightForwardStart >= WEIGHT_FORWARD_TIMEOUT) {
                inWeightMode = false;
                performTurn(STATE_REVERSE, STANDARD_TURN_TIME); // Reverse a bit before exiting weight mode
                resetNav();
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

    // --- Motor control ---
    switch (currentDriveState) {
        case STATE_FORWARD:        driveForward(); break;
        case STATE_FULL_FORWARD:  driveFullForward(); break;
        case STATE_FORWARD_LEFT:   driveForwardLeft(); break;
        case STATE_FORWARD_RIGHT:  driveForwardRight(); break;
        case STATE_TURN_LEFT:      turnLeft(); break;
        case STATE_TURN_RIGHT:     turnRight(); break;
        case STATE_FULL_TURN_LEFT:  fullTurnLeft(); break;
        case STATE_FULL_TURN_RIGHT: fullTurnRight(); break;
        case STATE_REVERSE:        driveBackward(); break;
    }
}
