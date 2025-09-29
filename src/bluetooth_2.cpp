#include "bluetooth_2.h"
#include "Arduino.h"
#include "task_navigation.h"
#include "sensor.h"

void bluetooth2Init() {
    Serial2.begin(115200);                     // Initialize Bluetooth
    Serial2.println("System Initialized. Bluetooth ready.");
    Serial2.println("Hello from Bluetooth 2");
}

void bluetooth2Task() {
    
    // delay(400);
    bool weightDetectedRight = getWeightDetectedRight();
    bool weightDetectedLeft = getWeightDetectedLeft();
    weight_sensor_readings_t weightReadings = getWeightSensorReading();

    Serial2.print("\nTR=");
    Serial2.print(weightReadings.topRightSensor);
    Serial2.print(" BR=");
    Serial2.print(weightReadings.bottomRightSensor);
    Serial2.print(" TL=");
    Serial2.print(weightReadings.topLeftSensor);
    Serial2.print(" BL=");
    Serial2.print(weightReadings.bottomLeftSensor);
    Serial2.print(" WEIGHT SIDE-");
    if (weightDetectedLeft) {
        Serial2.print("LEFT");
    } else if (weightDetectedRight) {
        Serial2.print("RIGHT");
    } else {
        Serial2.print("NONE");
    }
    Serial2.println(); // Add newline and flush buffer

    // sensor_readings_t sensorReadings = getSensorReading();

    // Serial2.print("    R=");
    // Serial2.print(sensorReadings.rightSensor);
    // Serial2.print(" RM=");
    // Serial2.print(sensorReadings.rightMidSensor);
    // Serial2.print(" LM=");
    // Serial2.println(sensorReadings.leftMidSensor);
    // Serial2.print(" L=");
    // Serial2.print(sensorReadings.leftSensor);

    // bool obstacleAvoidance = getObstacleAvoidanceMode();
    // bool wallFollowing = getWallFollowingMode();

    // if (obstacleAvoidance) {
    //     Serial2.print("\nMODE=OBSTACLE");
    // } else if (wallFollowing) {
    //     Serial2.print("\nMODE=WALL_FOLLOWING");
    // } else {
    //     Serial2.print("\nMODE=NAVIGATION");
    // }

}
