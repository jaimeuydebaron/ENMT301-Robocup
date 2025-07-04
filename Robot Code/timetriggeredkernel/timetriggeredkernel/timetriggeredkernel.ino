// A time triggered kernel based on the StepCounter kernel

// Includes
#include <Arduino.h>
#include "StateMachine.h"

#include "VL53Module.h"
#include "DriveMotor.h"
#include "CollectionServo.h"


// Declare tick definitions
#define TICK_FREQUENCY_HZ 1000

#define STATE_MACHINE_FREQUENCY_HZ 10
#define DRIVE_SENSORS_FREQUENCY_HZ 10

#define STATE_MACHINE_PERIOD_TICKS (STATE_MACHINE_FREQUENCY_HZ/TICK_FREQUENCY_HZ)
#define DRIVE_SENSORS_PERIOD_TICKS (DRIVE_SENSORS_FREQUENCY_HZ/TICK_FREQUENCY_HZ)

static uint stateMachineNextRun;
static uint checkDriveSensorsNextRun;

long getTick() {
  unsigned long currentTick = millis(); // Gets the current tick of the board since it first began running
  return currentTick;
}

void setup() {
  // Set initial tick
  unsigned long currentTick = getTick();

  // Set next run times
  stateMachineNextRun = currentTick + STATE_MACHINE_PERIOD_TICKS;
  checkDriveSensorsNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;

  // Initialize modules
  VL53ModuleInit();
  driveMotorInit();
  collectionServoInit();
}

void loop() {
  // Get the current tick
  unsigned long currentTick = getTick();

  // Update the VL53 sensors and drive motor based on the current tick
  if (currentTick > checkDriveSensorsNextRun) {
    VL53ModuleUpdate();
    checkDriveSensorsNextRun += DRIVE_SENSORS_PERIOD_TICKS;
  }






  
  // Execute the state machine logic at the defined frequency
  if (currentTick > stateMachineNextRun) {
    stateMachineExecute();
    stateMachineNextRun += STATE_MACHINE_PERIOD_TICKS;
  }

  delay(1); // Small delay to prevent busy-waiting, adjust as necessary
}
