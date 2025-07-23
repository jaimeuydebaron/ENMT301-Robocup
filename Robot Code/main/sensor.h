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

extern obstacle_info_t obstacleInfo;
extern sensor_readings_t sensorReading;

// Function declarations
void setObstacleInfo(bool left, bool right);

obstacle_info_t getObstacleInfo();

int getWeightSensor();

void VL53ModuleInit();

void VL53ModuleUpdate();

#endif // SENSOR_H
