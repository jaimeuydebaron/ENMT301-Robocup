#ifndef TASK_DEPOSIT_H
#define TASK_DEPOSIT_H

// Define the enum
typedef enum {
    TURNING,     
    IDLE,
    WAITING,
    CLOSING
} DepositStage;

// Make the stage variable accessible from other files
extern DepositStage currentDepositStage;

// Timing variables for non-blocking actions
extern bool actionInProgress;
extern unsigned long actionStartTime;
extern unsigned long actionDuration;

// Counter for number of times returned to base
extern int returnBaseCount;

// Declare the functions
void disposeWeight();
void shakeMotors();
void performAction(DepositStage stage, unsigned long durationMs, void (*actionFunc)());

#endif

