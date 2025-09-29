#include "task_navigation.h"
#include "task_deposit.h"
#include "task_collection.h"
#include "drive_motor.h"
#include "sensor.h"
#include "led.h"
#include "limit_switch.h"

NavigationState currentDriveState = STATE_FORWARD;

unsigned long lastWallDetectedTime;

#define NO_WALL_TIMEOUT 1500 // 1 second

#define WALL_DETECTION_UPPER_THRESHOLD 300
#define WALL_DETECTION_LOWER_THRESHOLD 200

#define DIFFERENTIAL_SENSOR_THRESHOLD 400
#define DIFFERENTIAL_SENSOR_DISTANCE_THRESHOLD 350

#define WEIGHT_TRIGGER_HOLD_MS         100   // must stay true this long before we trigger
#define WEIGHT_RETRIGGER_COOLDOWN_MS  1000   // wait this long after any weight action

#define STABILITY_TICK_THRESHOLD 130

unsigned long turnStartTime = 0;
unsigned long duration = 0;
bool isTurning = false;

int leftError = 0;
int rightError = 0;
int bottomError = 0;

bool looksLikeWeight = false;

bool weightDetected = false;

// Timer variables for condition stability (500+ ticks)
unsigned long conditionStartTick = 0;
bool conditionStable = false;
int lastConditionType = 0; // 0=none, 1=left, 2=right, 3=middle

unsigned long weightCondStartMs = 0;   // when the trigger condition first became true
bool weightCondLatched = false;
unsigned long lastWeightActionMs = 0;  // when we last executed a weight turn/forward

void initNav() {
  lastWallDetectedTime = millis();
}

void resetNav() {
    currentDriveState = STATE_FORWARD;
    lastWallDetectedTime = millis();
    turnStartTime = 0;
    duration = 0;
    isTurning = false;
    
    // Reset weight detection timer variables
    conditionStartTick = 0;
    conditionStable = false;
    lastConditionType = 0;

        // NEW
    weightCondStartMs = 0;
    weightCondLatched = false;
    lastWeightActionMs = 0;
}



// Update the navigation state based on obstacle sensor info
void updateNavigationState() {
    // resetLED();
    
    leftError = abs(weightSensorReading.topLeftSensor - weightSensorReading.bottomLeftSensor);
    rightError = abs(weightSensorReading.topRightSensor - weightSensorReading.bottomRightSensor);

    looksLikeWeight =
    ((leftError  > DIFFERENTIAL_SENSOR_THRESHOLD && weightSensorReading.bottomLeftSensor  < DIFFERENTIAL_SENSOR_DISTANCE_THRESHOLD) ||
        (rightError > DIFFERENTIAL_SENSOR_THRESHOLD && weightSensorReading.bottomRightSensor < DIFFERENTIAL_SENSOR_DISTANCE_THRESHOLD)) && (collectedWeightCount < MAX_WEIGHT_COLLECTIONS);

    unsigned long nowMs = millis();
    bool inCooldown = (nowMs - lastWeightActionMs) < WEIGHT_RETRIGGER_COOLDOWN_MS;

    // Don’t trigger while turning or during cooldown
    if (inCooldown && looksLikeWeight) {
        if (!weightCondLatched) {
            weightCondLatched = true;
            weightCondStartMs = nowMs;        // start hold timer
        }
        if ((nowMs - weightCondStartMs) >= WEIGHT_TRIGGER_HOLD_MS) {
            // condition held long enough → do one detection, then stop
            weightCondLatched = false;
            weightDetection();
            weightDetected = true;
            Serial.print("\nleftError: ");  Serial.print(leftError);
            Serial.print(" rightError: ");  Serial.print(rightError);
            return;
        }
    } else {
        // condition went false OR we’re turning OR cooldown active → reset hold
        weightCondLatched = false;
    }

    if (returnBaseCount % 2 == 0) {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingLeft();
            // Serial.print("\nNOT FOLLOWING WEIGHTS");
        } else {
            obstacleAvoidanceLeft();
            // Serial.print("\nNOT FOLLOWING WEIGHTS");
        }
    } else {
        if (!obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
            wallFollowingRight();
            // Serial.print("\nNOT FOLLOWING WEIGHTS");
        } else {
            obstacleAvoidanceRight();
            // Serial.print("\nNOT FOLLOWING WEIGHTS");
        }
    }
    // Serial.print("\nWALL SENSING: TRUE");
}

bool getWeightDetected() {
    return weightDetected;;
}   

bool getTurning() {
    return isTurning;
}

void weightDetection() {
    // Calculate current sensor difference
    bottomError = abs(weightSensorReading.bottomLeftSensor - weightSensorReading.bottomRightSensor);
    Serial.print("\nbottomError: "); Serial.print(bottomError);
    
    // Determine current condition type
    int currentCondition = 0; // 0=none, 1=left, 2=right, 3=middle
    
    if (bottomError > DIFFERENTIAL_SENSOR_THRESHOLD && weightSensorReading.bottomLeftSensor > weightSensorReading.bottomRightSensor) {
        currentCondition = 2; // Right side weight
    } else if (bottomError > DIFFERENTIAL_SENSOR_THRESHOLD && weightSensorReading.bottomLeftSensor < weightSensorReading.bottomRightSensor) {
        currentCondition = 1; // Left side weight
    } else if (bottomError <= DIFFERENTIAL_SENSOR_THRESHOLD) {
        currentCondition = 3; // Middle weight
    }
    
    unsigned long currentTick = millis();
    
    // Check if condition has changed
    if (currentCondition != lastConditionType) {
        // Condition changed, reset stability tracking
        conditionStartTick = currentTick;
        conditionStable = false;
        lastConditionType = currentCondition;
        Serial.print("\nCondition changed, resetting tick counter");
        return;
    }
    
    // Same condition - check if it's been stable long enough
    if (currentCondition != 0 && !conditionStable) {
        unsigned long ticksElapsed = currentTick - conditionStartTick;
        
        if (ticksElapsed > STABILITY_TICK_THRESHOLD) {
            conditionStable = true;
            Serial.print("\nCondition stable for "); Serial.print(ticksElapsed); Serial.print(" ticks, executing action");
            
            // Execute the appropriate action based on stable condition
            switch (currentCondition) {
                case 1: // Left
                    performTurn(STATE_TURN_LEFT, 500);
                    lastWeightActionMs = millis();
                    Serial.print("\nWEIGHT DETECTED: LEFT");
                    break;
                case 2: // Right
                    performTurn(STATE_TURN_RIGHT, 500);
                    lastWeightActionMs = millis();
                    Serial.print("\nWEIGHT DETECTED: RIGHT");
                    break;
                case 3: // Middle
                    performTurn(STATE_FORWARD, 1000);
                    lastWeightActionMs = millis();
                    Serial.print("\nWEIGHT DETECTED: MIDDLE");
                    break;
            }
        } else {
            Serial.print("\nWaiting for stability: ");
            Serial.print(ticksElapsed);
            Serial.print("/");
            Serial.print(STABILITY_TICK_THRESHOLD);
            Serial.print(" ticks");
        }
    }
}

void obstacleAvoidanceLeft() {
    if (obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleMidRight) {
        currentDriveState = STATE_TURN_RIGHT;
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

    if (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT) {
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
                } else if (sensorReading.leftSensor < WALL_DETECTION_UPPER_THRESHOLD && 
                    sensorReading.leftSensor > WALL_DETECTION_LOWER_THRESHOLD) {
                    currentDriveState = STATE_FORWARD;
                } else if (sensorReading.leftSensor < WALL_DETECTION_LOWER_THRESHOLD) {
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

    if (millis() - lastWallDetectedTime >= NO_WALL_TIMEOUT) {
        currentDriveState = STATE_TURN_RIGHT;
        // Serial.print("\nWALL SENSING: FALSE");
        performTurn(STATE_TURN_RIGHT, 500);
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
void handleNavigation() {
    if (isTurning) {
        // Continue turn until timeout finishes
      performTurn(currentDriveState, (turnStartTime + duration) - millis());  // duration doesn't matter here
    } else {
        updateNavigationState(); // Only update if not turning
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
