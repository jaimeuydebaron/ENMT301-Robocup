#include "task_collection.h"

#include "drive_motor.h"
#include "collection_servo.h"
#include "inductive_sensor.h"
#include <Arduino.h>

RealWeightStage realStage = REAL_STAGE_COLLECT;
FakeWeightStage fakeStage = FAKE_STAGE_BACKWARD;

weight_type_t currentWeightType;

unsigned long actionStartTime = 0;

bool isHandlingWeight = false;

bool weightHandled = false;

bool weightCollected = false; // Flag to indicate if a real weight has been collected

int collectedWeightCount = 0;  // Global counter
const int MAX_WEIGHT_COLLECTIONS = 2;


bool isHandleingWeightDone() {
  return weightHandled;
}

void resetWeightHandling() {
  realStage = REAL_STAGE_COLLECT;
  fakeStage = FAKE_STAGE_BACKWARD;
  isHandlingWeight = false;
  weightHandled = false; // If you have an UNKNOWN or default value
  actionStartTime = 0;
  weightCollected = false; // Reset the flag
}


bool handleRealWeight() {
  switch (realStage) {
    case REAL_STAGE_COLLECT:
    {      
      collectionServoCollect();
      actionStartTime = millis();
      realStage = REAL_STAGE_WAIT_AFTER_COLLECT;
      break;
    }

    case REAL_STAGE_WAIT_AFTER_COLLECT: 
    {
      if (millis() - actionStartTime >= 1000) {
        collectionServoReset();   
        actionStartTime = millis();
        realStage = REAL_STAGE_DONE;
      }
      break;
    }

    case REAL_STAGE_DONE: 
    {
      if (millis() - actionStartTime >= 500) {
        realStage = REAL_STAGE_COLLECT;
        return true;  // Done
      }
      break;
    }
  }
  return false;  // Still running
}

bool handleFakeWeight() {
  switch (fakeStage) {
    case FAKE_STAGE_BACKWARD: 
    {
      driveBackward();
      actionStartTime = millis();
      fakeStage = FAKE_STAGE_TURN;
      break;
    }

    case FAKE_STAGE_TURN:
    {
      if (millis() - actionStartTime >= 1000) {
        turnRight();
        actionStartTime = millis();
        fakeStage = FAKE_STAGE_FORWARD;
      }
      break;
    }

    case FAKE_STAGE_FORWARD:
    {
      if (millis() - actionStartTime >= 1000) {
        driveForward();
        actionStartTime = millis();
        fakeStage = FAKE_STAGE_DONE;
      }
      break;
    }
      

    case FAKE_STAGE_DONE:
    {
      if (millis() - actionStartTime >= 500) {
        fakeStage = FAKE_STAGE_BACKWARD;
        return true;  // Done
      }
      break;
    }
  }

  return false;  // Still running
}

void handleWeightCollection() {
  if (!isHandlingWeight) {
    weight_type_t sensorReading = getInductiveSensor();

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
        weightHandled = true;
        break;
    }
    return;  // Exit early; let next loop cycle handle it
  }

  if (collectedWeightCount >= MAX_WEIGHT_COLLECTIONS) {
    collectionServoCollect();      // lock servo in COLLECT
    weightHandled = true;          // tell state machine we're done here
    return;
  }

  // In-progress weight handling
  bool done = false;

  if (currentWeightType == REAL_WEIGHT) {
    done = handleRealWeight();
  } else if (currentWeightType == FAKE_WEIGHT) {
    done = handleFakeWeight();
  }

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
        collectionServoCollect();     
  }

  }

}

bool getWeightCollectedFlag() {
  return weightCollected;
}

void resetCollectedWeightCounter() {
  collectedWeightCount = 0;
  // re-enable weight handling next time STATE_DRIVE sees a weight
  // also release the servo so it's ready to collect again
  collectionServoReset();
  Serial.println("Collected weight counter reset after shake.");
}