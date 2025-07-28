#include <Arduino.h>
#include <stdbool.h>

#include "inductive_sensor.h"

#define INDUCTIVE_SENSOR_PIN 2  // Define the pin for the inductive sensor

int inductiveSensorValue = 1; // Inductive sensor reads 2 without a weight
bool realWeight = false;

bool getInductiveSensor() {
  inductiveSensorValue = digitalRead(INDUCTIVE_SENSOR_PIN);
  if (inductiveSensorValue == 0) {
    realWeight = true;
  } else {
    realWeight = false;
  }
  return realWeight;
}