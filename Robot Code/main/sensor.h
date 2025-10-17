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
    int topRightSensor;
    int topLeftSensor;
    int bottomRightSensor;
    int bottomLeftSensor;
} weight_sensor_readings_t;

extern obstacle_info_t obstacleInfo;
extern sensor_readings_t sensorReading;
extern weight_sensor_readings_t weightSensorReading;
// Function declarations
obstacle_info_t getObstacleInfo();
sensor_readings_t getSensorReadings();

obstacle_info_t getObstacleInfo();

weight_sensor_readings_t getWeightSensorReading();

sensor_readings_t getSensorReading();

void initVL53Module();

void VL53ModuleUpdate();

#endif // SENSOR_H
 