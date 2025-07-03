// A time triggered kernel based on the StepCounter kernel

// Includes
#include <Arduino.h>
#include "StateMachine.h"


// Declare tick definitions
#define TICK_FREQUENCY_HZ 1000

#define STATE_MACHINE_FREQUENCY_HZ 10

#define STATE_MACHINE_PERIOD_TICKS (STATE_MACHINE_FREQUENCY_HZ/TICK_FREQUENCY_HZ)

static int stateMachineNextRun;

long getTick() {
  unsigned long currentTick = millis(); // Gets the current tick of the board since it first began running
  return currentTick;
}

void setup() {
  // put your setup code here, to run once:
  unsigned long currentTick = getTick();
  stateMachineNextRun = currentTick + STATE_MACHINE_PERIOD_TICKS;
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTick = getTick();
  if (currentTick > stateMachineNextRun) {
    state_machine_execute();
    stateMachineNextRun += STATE_MACHINE_PERIOD_TICKS;
  }
}
