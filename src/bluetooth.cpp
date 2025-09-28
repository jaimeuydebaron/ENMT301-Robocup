#include "bluetooth.h"
#include "task_navigation.h"
#include <string.h>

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

  // ---- Periodic Data Transmission ----
  if (millis() - lastSend > 1000) {
    if (weightPosition != none) {
      BT.print("Weight Seen:\n");
      BT.print(weightPosition == left ? "Left\n" : "Right\n");
    } else {
      BT.print("No Weight\n");
    }
    lastSend = millis();
  }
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
