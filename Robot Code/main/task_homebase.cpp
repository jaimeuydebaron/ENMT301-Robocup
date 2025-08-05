#include "task_homebase.h"
#include "colour_sensor.h"
#include <Arduino.h>

// Call this from your state machine to check and print homebase status
bool checkHomebase() {
  getColourSensor();     // Updates currentColourReading & calls isHomeBase()
  return isHomeBase();   // Returns true if close to base
}
