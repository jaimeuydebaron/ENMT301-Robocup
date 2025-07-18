// Header file for the state machine implementation
#ifndef STATEMACHINE_H
#define STATEMACHINE_H
#include <Arduino.h>

// Define the system states as an enum
typedef enum {
    STATE_INITIAL_WAIT,
    STATE_DRIVE,
    STATE_WEIGHT_DETECTED,
    STATE_WEIGHT_COLLECTED,
    STATE_WEIGHT_DEPOSIT // Potential to add more states such as STATE_RETURN_HOME when we have a navigation method that is able to return home
} system_state_t ;

// Function to execute the state machine logic, should be implemented elsewhere
void stateMachineExecute();
void handleWeightDetectionAndCollection();

#endif
