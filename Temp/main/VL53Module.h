#ifndef VL53MODULE_H
#define VL53MODULE_H

#include <Wire.h>
#include <VL53L0X.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>
#include <Servo.h>

class VL53Module {
public:
  VL53Module();

  void begin();
  void update();

private:
  static const byte SX1509_ADDRESS = 0x3F;
  static const uint8_t sensorCount = 2;
  static const uint8_t VL53L0X_ADDRESS_START = 0x30;
  static const uint8_t VL53L1X_ADDRESS_START = 0x35;

  uint8_t xshutPinsL0[8] = {1, 6};
  uint8_t xshutPinsL1[8] = {0, 7};

  SX1509 io;
  VL53L0X sensorsL0[sensorCount];
  VL53L1X sensorsL1[sensorCount];

  Servo myservoA, myservoB;
};

#endif
