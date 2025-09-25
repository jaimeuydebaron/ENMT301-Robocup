#ifndef ROBOT_STATE_H
#define ROBOT_STATE_H

// // Header file for the state machine implementation
// #define     XSTATE_INITIAL_WAIT 0
// #define     XSTATE_DRIVE 1
// #define     XSTATE_WEIGHT_DETECTED 2
// #define     XSTATE_WEIGHT_COLLECTED 3
// #define     XSTATE_WEIGHT_DEPOSIT 4

#include <Arduino.h>

// Define the system states as an enum
typedef enum {
    STATE_INITIAL_WAIT,
    STATE_DRIVE,
    STATE_ALIGN,
    STATE_WEIGHT_DETECTED,
    STATE_WEIGHT_COLLECTED,
    STATE_HOME_BASE // Potential to add more states such as STATE_RETURN_HOME when we have a navigation method that is able to return home
} system_state_t ;

extern system_state_t currentState; 
// Function to execute the state machine logic, should be implemented elsewhere
void stateMachineExecute();

#endif
