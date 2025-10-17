#include "sensor.h"

obstacle_info_t obstacleInfo = {false, false, false, false};
sensor_readings_t sensorReading = {0, 0, 0, 0};
weight_sensor_readings_t weightSensorReading = {0, 0, 0, 0};

// Constants
static const byte SX1509_ADDRESS = 0x3F;
static const uint8_t sensorCountL0 = 4;
static const uint8_t sensorCountL1 = 4;
static const uint8_t VL53L0X_ADDRESS_START = 0x30;
static const uint8_t VL53L1X_ADDRESS_START = 0x35;

// Variables
uint8_t xshutPinsL0[8] = {3, 4, 2, 5};
uint8_t xshutPinsL1[8] = {0, 7, 1, 6};

SX1509 drive_sensor_io;
VL53L0X sensorsL0[sensorCountL0];
VL53L1X sensorsL1[sensorCountL1];      


void initVL53Module() {
  Serial.begin(115200);
  drive_sensor_io.begin(SX1509_ADDRESS);

  Wire.begin();
  Wire.setClock(400000);

  // Reset sensors
  for (uint8_t i = 0; i < sensorCountL0 + sensorCountL1; i++) {
    drive_sensor_io.pinMode(xshutPinsL0[i], OUTPUT);
    drive_sensor_io.digitalWrite(xshutPinsL0[i], LOW);
    drive_sensor_io.pinMode(xshutPinsL1[i], OUTPUT);
    drive_sensor_io.digitalWrite(xshutPinsL1[i], LOW);
  }

  // Init VL53L0X sensors
  for (uint8_t i = 0; i < sensorCountL0; i++) {
    drive_sensor_io.digitalWrite(xshutPinsL0[i], HIGH);
    delay(10);

    sensorsL0[i].setTimeout(500);
    if (!sensorsL0[i].init()) {
      Serial.print("Failed to detect sensor L0 ");
      Serial.println(i);
      while (1);
    }
    sensorsL0[i].setAddress(VL53L0X_ADDRESS_START + i);
    sensorsL0[i].startContinuous(50);
  }

  // Init VL53L1X sensors
  for (uint8_t i = 0; i < sensorCountL1; i++) {
    drive_sensor_io.digitalWrite(xshutPinsL1[i], HIGH);
    delay(10);

    sensorsL1[i].setTimeout(500);
    if (!sensorsL1[i].init()) {
      Serial.print("Failed to detect sensor L1 ");
      Serial.println(i);
      while (1);
    }
    sensorsL1[i].setAddress(VL53L1X_ADDRESS_START + i);
    sensorsL1[i].startContinuous(50);
  }
}

obstacle_info_t getObstacleInfo() {
  return obstacleInfo;
}

weight_sensor_readings_t getWeightSensorReading() {
  return weightSensorReading;
}

sensor_readings_t getSensorReading() {
  return sensorReading;
}

void VL53ModuleUpdate() {
  
  // uint8_t xshutPinsL0[8] = {3, 4, 2, 5};
  // uint8_t xshutPinsL1[8] = {0, 7, 1, 6};


  sensorReading.rightSensor = sensorsL1[0].readRangeContinuousMillimeters();
  sensorReading.rightMidSensor = sensorsL1[2].readRangeContinuousMillimeters();
  sensorReading.leftMidSensor = sensorsL1[3].readRangeContinuousMillimeters();
  sensorReading.leftSensor = sensorsL1[1].readRangeContinuousMillimeters();

  weightSensorReading.topRightSensor = sensorsL0[0].readRangeContinuousMillimeters();
  weightSensorReading.topLeftSensor = sensorsL0[1].readRangeContinuousMillimeters();
  weightSensorReading.bottomRightSensor = sensorsL0[2].readRangeContinuousMillimeters();
  weightSensorReading.bottomLeftSensor = sensorsL0[3].readRangeContinuousMillimeters();

  // Serial.print("\nTRUE RIGHT: ");
  // Serial.print(sensorReading.rightSensor);
  // Serial.print("\nTRUE RIGHT MID: ");
  // Serial.print(sensorReading.rightMidSensor);
  // Serial.print("\nTRUE LEFT MID: ");
  // Serial.print(sensorReading.leftMidSensor);
  // Serial.print("\nTRUE LEFT: ");
  // Serial.println(sensorReading.leftSensor);

  obstacleInfo.obstacleRight = (sensorReading.rightSensor < 300);
  obstacleInfo.obstacleMidRight = (sensorReading.rightMidSensor < 300);
  obstacleInfo.obstacleMidLeft = (sensorReading.leftMidSensor < 300);
  obstacleInfo.obstacleLeft = (sensorReading.leftSensor < 300);

  // Serial.print("\nTOP RIGHT: "); Serial.print(weightSensorReading.topRightSensor);
  // Serial.print(" TOP LEFT: "); Serial.print(weightSensorReading.topLeftSensor);
  // Serial.print(" BOT RIGHT: "); Serial.print(weightSensorReading.bottomRightSensor);
  // Serial.print(" BOT LEFT: "); Serial.println(weightSensorReading.bottomLeftSensor);


  // Serial.print("\nOBSTICALE_RIGHT: ");
  // Serial.print(obstacleInfo.obstacleRight);
  // Serial.print("\nOBSTICALE_MID_RIGHT: ");
  // Serial.print(obstacleInfo.obstacleMidRight);
  // Serial.print("\nOBSTICALE_MID_LEFT: ");
  // Serial.print(obstacleInfo.obstacleMidLeft);
  // Serial.print("\nOBSTICALE_LEFT: ");
  // Serial.print(obstacleInfo.obstacleLeft);


}