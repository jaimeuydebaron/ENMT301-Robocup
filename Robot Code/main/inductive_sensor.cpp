#include <Arduino.h>
#include <stdbool.h>

#include "inductive_sensor.h"

#define INDUCTIVE_SENSOR_PIN 2  // Define the pin for the inductive sensor

int inductiveSensorValue = 1; // Inductive sensor reads 1 without a weight
bool realWeight = false;
weight_type_t weightType = FAKE_WEIGHT; // Default to fake weight

weight_type_t getInductiveSensor() {
  inductiveSensorValue = digitalRead(INDUCTIVE_SENSOR_PIN);
  if (inductiveSensorValue == 1) { // Inductive sensor returns no weight at 1
    weightType = FAKE_WEIGHT; // No weight detected;
  } else {
    weightType = REAL_WEIGHT;
  }
  return weightType;
}
