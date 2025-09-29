#include "task_navigation.h"
#include "task_deposit.h"
#include "drive_motor.h"
#include "sensor.h"
#include "task_collection.h"
#include "imu.h"

// Navigation state variables
NavigationState currentDriveState = STATE_FORWARD;
extern obstacle_info_t obstacleInfo;
extern weight_sensor_readings_t weightSensorReading;
extern sensor_readings_t sensorReading;

// Wall-following watchdog
unsigned long lastWallDetectedTime;
#define NO_WALL_TIMEOUT 1500 // Timeout if no wall detected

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
#define TURN_AROUND_TIME 1200

// Forward watchdog after weight detection
unsigned long weightForwardStart = 0;
#define WEIGHT_FORWARD_TIMEOUT 1500 // Forward timeout after weight detected

// Weight detection system
bool weightDetectedLeft = false;
bool weightDetectedRight = false;
bool inWeightMode = false;
#define WEIGHT_DETECTION_THRESHOLD 150 // Minimum difference to detect weight
#define WEIGHT_DISTANCE_UPPER_THRESHOLD 300
#define WEIGHT_DISTANCE_LOWER_THRESHOLD 50

// Weight override system
bool isWeightOverride = false;
unsigned long weightOverrideStart = 0;
unsigned long weightOverrideDuration = 0;
NavigationState weightDriveState = STATE_FORWARD;
bool usingWeightOverride = false;

// Weight detection confirmation system
unsigned long weightDetectionStart = 0;
bool weightDetectionActive = false;
#define WEIGHT_CONFIRMATION_TIME 0 // ms robot must continuously detect weight

// Obstacle avoidance or wall following mode flags
bool obstacleAvoidanceMode = false;
bool wallFollowingMode = false;

// Initialize navigation
void initNav() {
    lastWallDetectedTime = millis(); // Set initial wall detection timestamp
}

// Reset navigation state
void resetNav() {
    currentDriveState = STATE_FORWARD;
    lastWallDetectedTime = millis();
    turnStartTime = 0;
    duration = 0;
    isTurning = false;
    isWeightOverride = false;
}

// Accessors for detection flags
bool getWeightDetectedLeft() { return weightDetectedLeft; }
bool getWeightDetectedRight() { return weightDetectedRight; }
bool getUsingWeightOverride() { return usingWeightOverride; }
bool getInWeightMode() { return inWeightMode; }
bool getObstacleAvoidanceMode() { return obstacleAvoidanceMode; }
bool getWallFollowingMode() { return wallFollowingMode; }
NavigationState getCurrentDriveState() { return currentDriveState; }

// Trigger weight override turn
void triggerWeightOverride(NavigationState direction, unsigned long durationMs) {
    isWeightOverride = true;
    weightOverrideStart = millis();
    weightOverrideDuration = durationMs;
    weightDriveState = direction;
}

// Update navigation state using sensors
void updateNavigationState() {
    obstacleInfo = getObstacleInfo(); // Read obstacle sensors
    weightSensorReading = getWeightSensorReading(); // Read weight sensors
    sensorReading = getSensorReading(); // Read wall sensors
    
    // Weight detection logic
    weightDetectedRight = abs(weightSensorReading.topRightSensor - weightSensorReading.bottomRightSensor) > WEIGHT_DETECTION_THRESHOLD &&
                        weightSensorReading.bottomRightSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD;
    weightDetectedLeft = abs(weightSensorReading.topLeftSensor - weightSensorReading.bottomLeftSensor) > WEIGHT_DETECTION_THRESHOLD &&
                        weightSensorReading.bottomLeftSensor < WEIGHT_DISTANCE_UPPER_THRESHOLD;

    // Weight detection confirmation with sustained time
    if (weightDetectedLeft || weightDetectedRight) {
        if (!weightDetectionActive) {
            weightDetectionActive = true; // Start timer for first detection
            weightDetectionStart = millis();
        }

        if (millis() - weightDetectionStart >= WEIGHT_CONFIRMATION_TIME) {
            Serial.print("\n ✅ WEIGHT CONFIRMED: TRUE");

            if (weightDetectedLeft) {
                triggerWeightOverride(STATE_TURN_LEFT, SUPA_LONG_TURN_TIME);
                // Serial2.println(" WEIGHT LEFT\r\n");
            } else if (weightDetectedRight) {
                triggerWeightOverride(STATE_TURN_RIGHT, SUPA_LONG_TURN_TIME);
                // Serial2.println(" WEIGHT RIGHT\r\n");
            }
            
            inWeightMode = true;
            return; // Skip normal navigation while in weight mode
        }
    } else {
        weightDetectionActive = false; // Reset if weight no longer detected
        // Serial2.println("No weight\r\n");
    }

    // Wall following vs obstacle avoidance logic
    if (returnBaseCount % 2 == 0) {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingLeft();
            wallFollowingMode = true;
            obstacleAvoidanceMode = false;
        } else {
            obstacleAvoidanceLeft();
            wallFollowingMode = false;
            obstacleAvoidanceMode = true;
        }
    } else {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingRight();
            wallFollowingMode = true;
            obstacleAvoidanceMode = false;
        } else {
            obstacleAvoidanceRight();
            wallFollowingMode = false;
            obstacleAvoidanceMode = true;
        }
    }
}

// Obstacle avoidance left logic
void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleRight) performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleLeft && obstacleInfo.obstacleRight) performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    else performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
}

// Wall following left logic
void wallFollowingLeft() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis(); // Reset wall timeout if wall detected
    }

    if (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT) {
        performTurn(STATE_TURN_LEFT, LONG_TURN_TIME); // Turn if no wall detected
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleRight) currentDriveState = STATE_FORWARD_LEFT;
        else if (sensorReading.leftSensor > WALL_DETECTION_UPPER_THRESHOLD) currentDriveState = STATE_FORWARD_LEFT;
        else if (sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD && sensorReading.leftSensor > WALL_DETECTION_LOWER_THRESHOLD) currentDriveState = STATE_FORWARD;
        else if (sensorReading.leftSensor < WALL_DETECTION_LOWER_THRESHOLD) currentDriveState = STATE_FORWARD_RIGHT;
    }
}

// Obstacle avoidance right logic
void obstacleAvoidanceRight() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleMidLeft && obstacleInfo.obstacleMidRight) performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleLeft) performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
    else if (!obstacleInfo.obstacleRight && obstacleInfo.obstacleLeft) performTurn(STATE_TURN_RIGHT, SHORT_TURN_TIME);
    else performTurn(STATE_TURN_LEFT, SHORT_TURN_TIME);
}

// Wall following right logic
void wallFollowingRight() {
    if (sensorReading.leftMidSensor < WALL_DETECTION_UPPER_THRESHOLD || sensorReading.rightMidSensor < WALL_DETECTION_UPPER_THRESHOLD ||
        sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD || sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD) {
        lastWallDetectedTime = millis(); // Reset wall timeout if wall detected
    }

    if (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT) {
        performTurn(STATE_TURN_RIGHT, LONG_TURN_TIME); // Turn if no wall detected
        lastWallDetectedTime = millis();
    } else {
        if (obstacleInfo.obstacleLeft) currentDriveState = STATE_FORWARD_RIGHT;
        else if (sensorReading.rightSensor > WALL_DETECTION_UPPER_THRESHOLD) currentDriveState = STATE_FORWARD_RIGHT;
        else if (sensorReading.rightSensor < WALL_DETECTION_UPPER_THRESHOLD && sensorReading.rightSensor > WALL_DETECTION_LOWER_THRESHOLD) currentDriveState = STATE_FORWARD;
        else if (sensorReading.rightSensor < WALL_DETECTION_LOWER_THRESHOLD) currentDriveState = STATE_FORWARD_LEFT;
    }
}

// Perform a timed turn
void performTurn(NavigationState direction, unsigned long durationMs) {
    if (!isTurning) {
        turnStartTime = millis(); // Start turn timer
        currentDriveState = direction;
        duration = durationMs;
        isTurning = true;
    } else {
        if (millis() - turnStartTime >= durationMs) isTurning = false; // End turn if duration passed
    }
}

// Handle navigation logic and control motors
void handleNavigation() {

    // --- Priority 0: Weight override (small initial turn) ---
    if (isWeightOverride) {
        usingWeightOverride = true;  // Indicate we are currently using weight override
        if (millis() - weightOverrideStart >= weightOverrideDuration) {
            // Weight override expired
            isWeightOverride = false;
        } else {
            // Continue turning in the override direction
            currentDriveState = weightDriveState;
        }
    }

    // --- Priority 1: Weight mode driving (after detecting weight) ---
    else if (inWeightMode) {
        bool weightCollected = getWeightCollectedFlag();

        // Exit weight mode if weight has been collected or no weight detected
        if (weightCollected || (!weightDetectedLeft && !weightDetectedRight)) {
            inWeightMode = false;
            resetNav();  // Reset navigation state machine
        } else {
            usingWeightOverride = true;

            // Ensure robot moves forward while in weight mode
            if (currentDriveState != STATE_FORWARD) {
                currentDriveState = STATE_FORWARD;
                weightForwardStart = millis();  // Start forward watchdog
            }

            // Forward watchdog: exit weight mode if stuck too long
            if (millis() - weightForwardStart >= WEIGHT_FORWARD_TIMEOUT) {
                inWeightMode = false;
                resetNav();
            }
        }
    }

    // --- Priority 2: Timed turn handling ---
    else if (isTurning) {
        usingWeightOverride = false;
        performTurn(currentDriveState, duration);  // Continue timed turn
    }

    // --- Priority 3: Normal navigation (wall/obstacle logic) ---
    else {
        usingWeightOverride = false;
        updateNavigationState();  // Update drive state based on sensors
    }

    // --- Motor control: execute action based on current drive state ---
    switch (currentDriveState) {
        case STATE_FORWARD:        driveForward(); break;      // Move straight forward
        case STATE_FORWARD_LEFT:   driveForwardLeft(); break;  // Curve slightly left
        case STATE_FORWARD_RIGHT:  driveForwardRight(); break; // Curve slightly right
        case STATE_TURN_LEFT:      turnLeft(); break;         // Rotate left in place
        case STATE_TURN_RIGHT:     turnRight(); break;        // Rotate right in place
        case STATE_REVERSE:        driveBackward(); break;    // Move backward
    }
}

