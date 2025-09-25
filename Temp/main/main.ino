// testing codes
#include "sensor.h"
#include "drive_motor.h"
#include "task_weight_finding.h"

#define TICK_FREQUENCY_HZ 1000

#define DRIVE_SENSORS_FREQUENCY_HZ 10

#define DRIVE_SENSORS_PERIOD_TICKS (TICK_FREQUENCY_HZ / DRIVE_SENSORS_FREQUENCY_HZ)

static uint checkDriveSensorsNextRun;
static uint driveMotorNextRun;

void setup() {
  // put your setup code here, to run once:
  unsigned long currentTick = millis();
  initVL53Module();
  initDriveMotor();
  checkDriveSensorsNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;
  driveMotorNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTick = millis(); 
  
  if (currentTick > checkDriveSensorsNextRun) {
    VL53ModuleUpdate();
    checkDriveSensorsNextRun += DRIVE_SENSORS_PERIOD_TICKS;
  }

  if (currentTick > driveMotorNextRun) {
      navToWeight();
      driveMotorNextRun += DRIVE_SENSORS_PERIOD_TICKS;
  }
}
