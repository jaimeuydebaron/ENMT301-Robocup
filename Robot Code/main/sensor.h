#ifndef SENSOR_H
#define SENSOR_H

#include <Wire.h>
#include <VL53L0X.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>
#include <Servo.h>

typedef struct {
    bool obstacleLeft;
    bool obstacleMidLeft;
    bool obstacleMidRight;
    bool obstacleRight;
} obstacle_info_t;

typedef struct {
    int rightSensor;
    int rightMidSensor;
    int leftMidSensor;
    int leftSensor;
} sensor_readings_t;

typedef struct {
    int toprightRampSensor;
    int topleftRampSensor;
    int bottomleftWeightSensor;
    int bottomrightWeightSensor;
} weight_sensor_reading_t;


typedef struct {
    bool weightLeft;
    bool weightRight;
    bool rampLeft;
    bool rampRight;

} weight_info_t;

extern obstacle_info_t obstacleInfo;
extern sensor_readings_t sensorReading;
extern weight_sensor_reading_t weightSensorReading;
extern weight_info_t weightInfo;

// Function declarations

void initVL53Module();

void VL53ModuleUpdate();

#endif // SENSOR_H
