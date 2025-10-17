#include "bluetooth.h"
#include "task_navigation.h"
#include <string.h>
#include "sensor.h"

// ====== Global Variables ======
static String command = "";                  // Stores incoming Bluetooth command
static unsigned long lastSend = 0;    // Timestamp for throttling outgoing data

// ====== Bluetooth Serial Object ======
// ====== Setup Function ======
void bluetooth_setup() {
  BT.begin(9600);                     // Initialize Bluetooth
  Serial.println("System Initialized. Bluetooth ready.");
}

// ====== Bluetooth Task Loop ======
void bluetooth_task() {
  // ---- Handle Incoming Bluetooth Data ----
  while (BT.available()) {
    char c = BT.read();
    Serial.write(c);                  // Echo received char to USB serial

    if (c == '\n' || c == '\r') {
      processCommand(command);       // Execute command when end of line received
      command = "";                  // Clear command buffer
    } else {
      command += c;                  // Build command string
    }
  }
  
  weight_sensor_readings_t weightReadings = getWeightSensorReading();
  // Can we read all the sensor values
  if (millis() - lastSend > 100) {
    BT.print("TR=");
    BT.print(weightReadings.topRightSensor);
    BT.print(" TL=");
    BT.print(weightReadings.topLeftSensor);
    BT.print(" BR=");
    BT.print(weightReadings.bottomRightSensor);
    BT.print(" BL=");
    BT.println(weightReadings.bottomLeftSensor);
    lastSend = millis();
  }

  // sensor_readings_t sensorReadings = getSensorReading();
  // // Can we read all the sensor values
  // if (millis() - lastSend > 100) {
  //   BT.print("R=");
  //   BT.print(sensorReadings.rightSensor);
  //   BT.print(" RM=");
  //   BT.print(sensorReadings.rightMidSensor);
  //   BT.print(" LM=");
  //   BT.print(sensorReadings.leftMidSensor);
  //   BT.print(" L=");
  //   BT.println(sensorReadings.leftSensor);
  //   lastSend = millis();
  // }

  // // ---- Periodic Data Transmission ----
  // if (millis() - lastSend > 1000) {
  //   if (weightDetected) {
  //     BT.print("Weight Seen\n");
  //   } else {
  //     BT.print("No Weight\n");
  //   }
  //   lastSend = millis();
  // }
}

void processCommand(const String& inCmd) {
  String cmd = inCmd;
  cmd.trim();                          // Remove surrounding whitespace
  cmd.toUpperCase();                   // Normalize

  Serial.print("Received command: ");
  Serial.println(cmd);

  if (cmd == "ADD") {
    // sensors.increaseColourThreshold();
  } else if (cmd == "MINUS") {
    // sensors.decreaseColourThreshold();
  } else {
    Serial.println("Unknown command. Use 'ADD' or 'MINUS'.");
  }
}
