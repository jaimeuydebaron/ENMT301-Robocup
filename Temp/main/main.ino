
//main file
#include "sensor.h"
#include "servo_moving.h"

SixtyKGServo ServoSystem;

#define TICK_FREQUENCY_HZ 1000

#define DRIVE_SENSORS_FREQUENCY_HZ 10

#define DRIVE_SENSORS_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_MACHINE_FREQUENCY_HZ)

static uint checkDriveSensorsNextRun;

void setup() {
  // put your setup code here, to run once:
  unsigned long currentTick = millis();
  initVL53Module();
  checkDriveSensorsNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTick = millis(); 
  
  if (currentTick > checkDriveSensorsNextRun) {
    VL53ModuleUpdate();
    checkDriveSensorsNextRun += DRIVE_SENSORS_PERIOD_TICKS;
  }
}
