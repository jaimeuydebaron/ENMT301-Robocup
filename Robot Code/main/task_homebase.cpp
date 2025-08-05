#include "task_homebase.h"
#include "colour_sensor.h"
#include <Arduino.h>

bool checkHomebase() {
  getColourSensor();     
  return isHomeBase();   
}
