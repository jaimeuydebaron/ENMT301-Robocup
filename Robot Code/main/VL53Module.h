#ifndef VL53MODULE_H
#define VL53MODULE_H

#include <Wire.h>
#include <VL53L0X.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>
#include <Servo.h>

typedef struct {
    bool obstacleLeft;
    bool obstacleRight;
} obstacle_info_t;

// Function declarations
void setObstacleInfo(bool left, bool right);
obstacle_info_t getObstacleInfo();
void VL53ModuleInit();
void VL53ModuleUpdate();

#endif
