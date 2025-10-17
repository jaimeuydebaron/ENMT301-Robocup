// Includes
#include <Arduino.h>

#include <Wire.h>
#include <VL53L0X.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>
#include <Servo.h>

#include "task_navigation.h"
#include "robot_state.h"
#include "sensor.h"
#include "drive_motor.h"
#include "collection_servo.h"
#include "limit_switch.h"
#include "colour_sensor.h"
#include "gate_servo.h"
#include "display.h"
#include "imu.h"
#include "bluetooth_2.h"

 
// Constants
#define TICK_FREQUENCY_HZ 1000

#define STATE_MACHINE_FREQUENCY_HZ 10
#define DRIVE_SENSORS_FREQUENCY_HZ 100
#define LIMIT_SWITCH_FREQUENCY_HZ 10
#define COLOUR_SENSOR_FREQUENCY_HZ 10
#define DISPLAY_FREQUENCY_HZ 10
#define IMU_FREQUENCY_HZ 100
#define BLUETOOTH_2_FREQUENCY_HZ 10

#define STATE_MACHINE_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_MACHINE_FREQUENCY_HZ)
#define DRIVE_SENSORS_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_MACHINE_FREQUENCY_HZ)
#define LIMIT_SWITCH_PERIOD_TICKS (TICK_FREQUENCY_HZ/LIMIT_SWITCH_FREQUENCY_HZ)
#define COLOUR_SENSOR_PERIOD_TICKS (TICK_FREQUENCY_HZ/COLOUR_SENSOR_FREQUENCY_HZ)
#define DISPLAY_PERIOD_TICKS (TICK_FREQUENCY_HZ/DISPLAY_FREQUENCY_HZ)
#define IMU_PERIOD_TICKS (TICK_FREQUENCY_HZ/IMU_FREQUENCY_HZ)
#define BLUETOOTH_2_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLUETOOTH_2_FREQUENCY_HZ)

// Change millis to get tick
#define getTick millis

static uint stateMachineNextRun;
static uint checkDriveSensorsNextRun;
static uint limitSwitchNextRun;
static uint colourSensorNextRun;
static uint displayNextRun;
static uint imuNextRun;
static uint bluetooth2NextRun;
unsigned long loopEnd = 0;

// Define switch 3 button
#define SWITCH3_PIN 20
bool startButton = false;
bool schedulerStarted = false;

void setup() {

  // Set initial tick
  unsigned long currentTick = getTick();

  // Set next run times
  stateMachineNextRun = currentTick + STATE_MACHINE_PERIOD_TICKS;
  checkDriveSensorsNextRun = currentTick + DRIVE_SENSORS_PERIOD_TICKS;
  limitSwitchNextRun = currentTick + LIMIT_SWITCH_PERIOD_TICKS;
  colourSensorNextRun = currentTick + COLOUR_SENSOR_PERIOD_TICKS;
  displayNextRun = currentTick + DISPLAY_PERIOD_TICKS;
  imuNextRun = currentTick + IMU_PERIOD_TICKS;
  bluetooth2NextRun = currentTick + BLUETOOTH_2_PERIOD_TICKS; 
  
  // Initialize modules
  initVL53Module();
  initDriveMotor();
  initCollectionServo();
  initColourSensor();
  gateServoInit();
  initNav();
  displayInit();
  imuInit();
  bluetooth2Init();
}

void loop() {

  startButton = digitalRead(SWITCH3_PIN);

  // If button pressed once, latch scheduler on
  if (startButton == HIGH && !schedulerStarted) {
    schedulerStarted = true;
  }

  // Only run scheduler if it has been started
  if (schedulerStarted) {
    unsigned long currentTick = getTick(); 
    
    if (currentTick > checkDriveSensorsNextRun) {
      VL53ModuleUpdate();
      checkDriveSensorsNextRun += DRIVE_SENSORS_PERIOD_TICKS;
    }

    if (currentTick > limitSwitchNextRun) {
      readLimitSwitch();
      limitSwitchNextRun += LIMIT_SWITCH_PERIOD_TICKS;
    }

    if (currentTick > colourSensorNextRun) {
      getColourSensor();
      colourSensorNextRun += COLOUR_SENSOR_PERIOD_TICKS;
    }
    
    if (currentTick > displayNextRun) {
      displayUpdate();
      displayNextRun += DISPLAY_PERIOD_TICKS;
    }

    if (currentTick > imuNextRun) {
      imuUpdate();
      getHeading();
      getAccelerationMagnitude();
      imuNextRun += IMU_PERIOD_TICKS;
    }

    if (currentTick > bluetooth2NextRun) {
      bluetooth2Task();
      bluetooth2NextRun += BLUETOOTH_2_PERIOD_TICKS;
    }

    if (currentTick > stateMachineNextRun) {
      stateMachineExecute();
      // unsigned long t1 = getTick();
      // Serial.print("State Machine Update duration (ms): ");s
      // Serial.println(t1 - currentTick);
      stateMachineNextRun += STATE_MACHINE_PERIOD_TICKS;
    }

    loopEnd = getTick();
    // unsigned long loopDuration = loopEnd - loopStart;
    // Serial.print("Loop Duration duration (ms): ");
    // Serial.println(loopDuration);
  }

  delay(1);
}

// #include "Arduino.h"
// #include "Servo.h"

// Servo myServoA, myServoB;

// void setup() {
//   // put your setup code here, to run once:

//   myServoA.attach(0); // Attach the servo to pin 0
//   myServoB.attach(1); // Attach the servo to pin 1
// }

// void loop() {
//   // put your main code here, to run repeatedly:
//   myServoA.writeMicroseconds(1990); // Set the servo to 90 degrees
//   myServoB.writeMicroseconds(1990); // Set the servo to 90 degrees
//   delay(2000);        // Wait for a second
//   myServoA.writeMicroseconds(1500);  // Set the servo to 0 degrees
//   myServoB.writeMicroseconds(1500);  // Set the servo to 0 degrees
//   delay(2500);        // Wait for a second
// }

// #include "Arduino.h"

// void setup() {

// }

// void loop() {
//   int sensorValue = digitalRead(21); // Read the value from the sensor
//   Serial.println(sensorValue); // Print the value to the Serial Monitor
//   delay(100); // Wait for 100 milliseconds before reading again
// }

// #include "Arduino.h"

// #define NAVIGATION_SWITCH_PIN 14 // Change to your desired pin number

// void setup() {
//   // put your setup code here, to run once:
//   pinMode(NAVIGATION_SWITCH_PIN, INPUT_PULLUP);
// }

// void loop() {
//   // put your main code here, to run repeatedly:
//   int pinState = digitalRead(NAVIGATION_SWITCH_PIN);
//   Serial.println(pinState); // Print the value to the Serial Monitor
//   delay(100); // Wait for 100 milliseconds before reading again
// }
