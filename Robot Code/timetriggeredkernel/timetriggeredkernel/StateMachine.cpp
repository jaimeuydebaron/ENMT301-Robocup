// A state machine implementation for a time-triggered kernel

#include "StateMachine.h"

// Private includes
#include "DriveMotor.h" // Include the DriveMotor header if needed for driving logic
#include "CollectionServo.h" // Include the CollectionServo header for collection logic

system_state_t currentState = STATE_INITIAL_WAIT; // Initialize the current state

void stateMachineExecute() {


    switch (currentState) {
        case STATE_INITIAL_WAIT:
            delay(1000); // Wait for 1 second before starting drive
            currentState = STATE_DRIVE;
            break;
        case STATE_DRIVE:

            driveMotorUpdate();
            break;
        case STATE_WEIGHT_DETECTED:
            // If the weight is detected, collect the item
            collectionServoCollect();
            break;
        case STATE_WEIGHT_COLLECTED:

            break;
        case STATE_WEIGHT_DEPOSIT:

            break;
        default:

            break;
    }
}  