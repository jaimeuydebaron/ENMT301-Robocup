#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <Arduino.h>
// ====== Bluetooth Serial Configuration ======
#define BT Serial7
// ============================================

// ====== Function Declarations ======
// Initializes the Bluetooth module
void bluetooth_setup();

// Handles incoming and outgoing Bluetooth communication
void bluetooth_task();

// Parses and responds to commands received via Bluetooth
void processCommand(const String& cmd);



#endif  // BLUETOOTH_H
