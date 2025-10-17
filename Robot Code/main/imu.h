#ifndef IMU_H
#define IMU_H

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

// Struct for float acceleration data
struct AccelDataFloat {
  float x;
  float y;
  float z;
};

extern uint16_t BNO055_SAMPLERATE_DELAY_MS;
extern Adafruit_BNO055 bno;

// Setup and update
void imuInit();
void imuUpdate();

// Heading in whole degrees [0–359]
int getHeading();

// Linear acceleration (floats, m/s²)
AccelDataFloat getAcceleration();

// Acceleration magnitude (float, smoothed with 10-sample moving average)
float getAccelerationMagnitude();

// Debug print helper
void printEvent(sensors_event_t* event);

#endif // IMU_H
