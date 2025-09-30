#ifndef TASK_COLLECTION_H
#define TASK_COLLECTION_H

typedef enum {
  REAL_STAGE_COLLECT,
  REAL_STAGE_WAIT_AFTER_COLLECT,
  REAL_STAGE_DONE
} RealWeightStage;

typedef enum {
  FAKE_STAGE_BACKWARD,
  FAKE_STAGE_TURN,
  FAKE_STAGE_FORWARD,
  FAKE_STAGE_DONE
} FakeWeightStage;

extern int collectedWeightCount;
extern const int MAX_WEIGHT_COLLECTIONS;

void resetCollectedWeightCounter();

int getCurrentWeightCount();

bool isHandleingWeightDone();

void resetWeightHandling();

bool getWeightCollectedFlag();

int getWeightCollectedCount();

bool handleRealWeight();

bool handleFakeWeight();

void handleWeightCollection();

#endif