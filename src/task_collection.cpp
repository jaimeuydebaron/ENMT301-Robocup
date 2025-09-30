#include "task_collection.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "inductive_sensor.h"
#include <Arduino.h>

// Weight handling stages
RealWeightStage realStage = REAL_STAGE_COLLECT;
FakeWeightStage fakeStage = FAKE_STAGE_BACKWARD;

// Current weight type being handled
weight_type_t currentWeightType;

// Action timing
unsigned long actionStartTime = 0;

// Flags for weight handling
bool isHandlingWeight = false;
bool weightHandled = false;
bool weightCollected = false; // Flag if a real weight has been collected

// Collected weight counter
int collectedWeightCount = 0;
const int MAX_WEIGHT_COLLECTIONS = 2;

// Check if current weight handling is done
bool isHandleingWeightDone() {
    return weightHandled;
}

// Reset weight handling state
void resetWeightHandling() {
    realStage = REAL_STAGE_COLLECT;
    fakeStage = FAKE_STAGE_BACKWARD;
    isHandlingWeight = false;
    weightHandled = false;
    actionStartTime = 0;
    weightCollected = false; // Reset flag
}

// Getter function for weight count
int getCurrentWeightCount() {
    return collectedWeightCount;
}

// Handle collection of a real weight
bool handleRealWeight() {
    switch (realStage) {
        case REAL_STAGE_COLLECT:      
            collectionServoCollect(); // Close servo to grab weight
            actionStartTime = millis();
            realStage = REAL_STAGE_WAIT_AFTER_COLLECT;
            break;

        case REAL_STAGE_WAIT_AFTER_COLLECT: 
            if (millis() - actionStartTime >= 1000) {
                collectionServoReset(); // Reset servo after collecting
                actionStartTime = millis();
                realStage = REAL_STAGE_DONE;
            }
            break;

        case REAL_STAGE_DONE: 
            if (millis() - actionStartTime >= 500) {
                realStage = REAL_STAGE_COLLECT; // Reset stage
                return true; // Done
            }
            break;
    }
    return false; // Still running
}

// Handle movement for a fake weight
bool handleFakeWeight() {
    switch (fakeStage) {
        case FAKE_STAGE_BACKWARD: 
            driveBackward(); // Move backward to simulate collection
            actionStartTime = millis();
            fakeStage = FAKE_STAGE_TURN;
            break;

        case FAKE_STAGE_TURN:
            if (millis() - actionStartTime >= 1000) {
                turnRight(); // Turn after moving back
                actionStartTime = millis();
                fakeStage = FAKE_STAGE_FORWARD;
            }
            break;

        case FAKE_STAGE_FORWARD:
            if (millis() - actionStartTime >= 1000) {
                driveForward(); // Move forward to complete fake collection
                actionStartTime = millis();
                fakeStage = FAKE_STAGE_DONE;
            }
            break;

        case FAKE_STAGE_DONE:
            if (millis() - actionStartTime >= 500) {
                fakeStage = FAKE_STAGE_BACKWARD; // Reset stage
                return true; // Done
            }
            break;
    }

    return false; // Still running
}

// Handle weight collection based on sensor reading
void handleWeightCollection() {
    if (!isHandlingWeight) {
        weight_type_t sensorReading = getInductiveSensor(); // Read weight type
            
        switch (sensorReading) {
            case REAL_WEIGHT:
                Serial.println("Real Weight Detected");
                currentWeightType = REAL_WEIGHT;
                isHandlingWeight = true;
                break;

            case FAKE_WEIGHT:
                Serial.println("Fake Weight Detected");
                currentWeightType = FAKE_WEIGHT;
                isHandlingWeight = true;
                break;

            default:
                Serial.println("Unknown Weight Type");
                weightHandled = true; // Skip handling
                break;
        }
        return; // Exit early, next loop handles actual action
    }

    // Max collection reached
    if (collectedWeightCount >= MAX_WEIGHT_COLLECTIONS) {
        collectionServoCollect(); // Lock servo in collect position
        weightHandled = true;     // Done handling
        return;
    }

    // Process current weight
    bool done = false;
    if (currentWeightType == REAL_WEIGHT) done = handleRealWeight();
    else if (currentWeightType == FAKE_WEIGHT) done = handleFakeWeight();

    // If handling finished
    if (done) {
        Serial.println("Weight handling complete");
        isHandlingWeight = false;
        weightHandled = true;

        if (currentWeightType == REAL_WEIGHT) {
            collectedWeightCount++;
            weightCollected = true;
            Serial.print("Total collected: ");
            Serial.println(collectedWeightCount);
        }

        if (collectedWeightCount >= MAX_WEIGHT_COLLECTIONS) {
            collectionServoCollect(); // Lock servo if max collected
        }
    }
}

// Get flag for whether a real weight has been collected
bool getWeightCollectedFlag() {
    return weightCollected;
}

int getWeightCollectedCount() {
    return collectedWeightCount; // or however you track the count
}

// Reset collected weight counter after shaking or other reset events
void resetCollectedWeightCounter() {
    collectedWeightCount = 0;
    collectionServoReset(); // Release servo for next collection
    Serial.println("Collected weight counter reset after shake.");
}
