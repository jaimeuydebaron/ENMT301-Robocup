#include "sensor.h"

#define OBSTACLE_THRESHOLD 300
#define WEIGHT_THRESHOLD 600

obstacle_info_t obstacleInfo = {false, false, false, false};
weight_info_t weightInfo = {false, false, false, false};
sensor_readings_t sensorReading = {0, 0, 0, 0};
weight_sensor_reading_t weightSensorReading = {0, 0, 0, 0};
int weightSensor;

// Constants
static const byte SX1509_ADDRESS = 0x3F;
static const uint8_t sensorCountL0 = 4;
static const uint8_t sensorCountL1 = 4;
static const uint8_t VL53L0X_ADDRESS_START = 0x30;
static const uint8_t VL53L1X_ADDRESS_START = 0x35;

// Variables
uint8_t xshutPinsL0[8] = {1, 6, 5, 2};
uint8_t xshutPinsL1[8] = {0, 7, 3, 4};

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

weight_info_t getWeightInfo() {
  return weightInfo;
}

void VL53ModuleUpdate() {
  sensorReading.rightSensor = sensorsL1[0].readRangeContinuousMillimeters();
  sensorReading.rightMidSensor = sensorsL0[0].readRangeContinuousMillimeters();
  sensorReading.leftMidSensor = sensorsL0[1].readRangeContinuousMillimeters();
  sensorReading.leftSensor = sensorsL1[1].readRangeContinuousMillimeters();

  weightSensorReading.bottomleftWeightSensor = sensorsL0[3].readRangeContinuousMillimeters();
  weightSensorReading.bottomrightWeightSensor = sensorsL0[2].readRangeContinuousMillimeters();
  weightSensorReading.topleftRampSensor = sensorsL1[3].readRangeContinuousMillimeters();
  weightSensorReading.toprightRampSensor = sensorsL1[2].readRangeContinuousMillimeters();

  Serial.print("\nTRUE RIGHT: ");
  Serial.print(sensorReading.rightSensor);
  Serial.print("\nTRUE RIGHT MID: ");
  Serial.print(sensorReading.rightMidSensor);
  Serial.print("\nTRUE LEFT MID: ");
  Serial.print(sensorReading.leftMidSensor);
  Serial.print("\nTRUE LEFT: ");
  Serial.println(sensorReading.leftSensor);


  Serial.print("\nTRUE BOTTOM LEFT WEIGHT: ");
  Serial.print(weightSensorReading.bottomleftWeightSensor);

  Serial.print("\nTRUE BOTTOM RIGHT WEIGHT: ");
  Serial.print(weightSensorReading.bottomrightWeightSensor);
  
  Serial.print("\nTRUE TOP LEFT RAMP: ");
  Serial.print(weightSensorReading.topleftRampSensor);

  Serial.print("\nTRUE TOP RIGHT RAMP: ");
  Serial.println(weightSensorReading.toprightRampSensor);

  obstacleInfo.obstacleRight = (sensorReading.rightSensor < OBSTACLE_THRESHOLD);
  obstacleInfo.obstacleMidRight = (sensorReading.rightMidSensor < OBSTACLE_THRESHOLD);
  obstacleInfo.obstacleMidLeft = (sensorReading.leftMidSensor < OBSTACLE_THRESHOLD);
  obstacleInfo.obstacleLeft = (sensorReading.leftSensor < OBSTACLE_THRESHOLD);

  weightInfo.weightLeft = (weightSensorReading.bottomleftWeightSensor < WEIGHT_THRESHOLD);
  weightInfo.weightRight = (weightSensorReading.bottomrightWeightSensor < WEIGHT_THRESHOLD);
  weightInfo.rampLeft = (weightSensorReading.topleftRampSensor < WEIGHT_THRESHOLD);
  weightInfo.rampRight = (weightSensorReading.toprightRampSensor < WEIGHT_THRESHOLD);
  

  Serial.print("\nOBSTACLE_RIGHT: ");
  Serial.print(obstacleInfo.obstacleRight);
  Serial.print("\nOBSTACLE_MID_RIGHT: ");
  Serial.print(obstacleInfo.obstacleMidRight);
  Serial.print("\nOBSTACLE_MID_LEFT: ");
  Serial.print(obstacleInfo.obstacleMidLeft);
  Serial.print("\nOBSTACLE_LEFT: ");
  Serial.print(obstacleInfo.obstacleLeft);


  Serial.print("\nWEIGHT_LEFT: ");
  Serial.print(weightInfo.weightLeft);
  Serial.print("\nWEIGHT_RIGHT: ");
  Serial.print(weightInfo.weightRight);
  Serial.print("\nRAMP_LEFT: ");
  Serial.print(weightInfo.rampLeft);
  Serial.print("\nRAMP_RIGHT: ");
  Serial.println(weightInfo.rampRight); 
}

