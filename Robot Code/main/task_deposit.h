#ifndef TASK_DEPOSIT_H
#define TASK_DEPOSIT_H

// Define the enum
typedef enum {
    IDLE,
    WAITING,
    CLOSING
} deposit_stage_t;
extern deposit_stage_t deposit_stage;
// Declare the function
void disposeWeight();

#endif
