// Includes
#include <Arduino.h>

#include <Wire.h>
#include <VL53L0X.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>
#include <Servo.h>

#include "robot_state.h"
#include "sensor.h"
#include "drive_motor.h"
#include "task_navigation.h"
#include "led.h"
#include "collection_servo.h"
#include "rear_sorting_servos.h"



// Declare tick definitions
#define TICK_FREQUENCY_HZ 1000

#define STATE_MACHINE_FREQUENCY_HZ 10
#define DRIVE_SENSORS_FREQUENCY_HZ 10

#define STATE_MACHINE_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_MACHINE_FREQUENCY_HZ)
#define DRIVE_SENSORS_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_MACHINE_FREQUENCY_HZ)

#define getTick millis

static uint stateMachineNextRun;
static uint checkDriveSensorsNextRun;



void setup() {
  // Set initial tick
  unsigned long currentTick = getTick();

  // Set next run times
  stateMachineNextRun = currentTick + STATE_MACHINE_PERIOD_TICKS;
  checkDriveSensorsNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;
 
  // Initialize modules
  initLED();
  VL53ModuleInit();
  driveMotorInit();
  initLED();
  collectionServoInit();
  initRearSortingServos();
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
