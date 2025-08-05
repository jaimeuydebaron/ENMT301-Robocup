#ifndef COLOUR_SENSOR_H
#define COLOUR_SENSOR_H

#include <stdint.h>

typedef struct{
    uint16_t red;
    uint16_t green;
    uint16_t blue;
    uint32_t clear; 
} colour_sensor_reading_t;

extern colour_sensor_reading_t currentColourReading;

void initColourSensor();

void getInitColourSensor();

bool getColourSensor();

bool isHomeBase();
#endif // COLOUR_SENSOR_H
