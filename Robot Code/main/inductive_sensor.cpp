#include <Arduino.h>
#include <stdbool.h>

#include "inductive_sensor.h"

// --- Pin definition ---
#define INDUCTIVE_SENSOR_PIN 2  // Pin connected to the inductive sensor

// --- Sensor state variables ---
int inductiveSensorValue = 1;       // Current reading from sensor (1 = no weight)
bool realWeight = false;            // Flag for real weight detection
weight_type_t weightType = FAKE_WEIGHT; // Default weight type

// --- Read the inductive sensor and determine weight type ---
weight_type_t getInductiveSensor() {
    inductiveSensorValue = digitalRead(INDUCTIVE_SENSOR_PIN); // Read sensor pin

    if (inductiveSensorValue == 1) {   // No weight detected
        weightType = FAKE_WEIGHT;      // Assign fake weight
    } else {                            // Weight detected
        weightType = REAL_WEIGHT;      // Assign real weight
    }

    return weightType;                  // Return current weight type
}
