#include <Wire.h> // Include the I2C library (required)

int sensorValue; // Variable to hold the state of the AIO6 pin

void readLimitSwitch() {
  sensorValue = digitalRead(21); // Read the value from the sensor
//   Serial.print("\nLimit Switch State: ");
//   Serial.println(sensorValue); // Print the value to the Serial Monitor
}

bool isLimitSwitchedClosed() {
  return sensorValue == LOW;
}