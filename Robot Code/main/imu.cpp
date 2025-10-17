#include "imu.h"
#include <math.h>  // for sqrt() and round()

uint16_t BNO055_SAMPLERATE_DELAY_MS = 100;
Adafruit_BNO055 bno(55, 0x28, &Wire1);

sensors_event_t orientationData;

// ---------------------------
// Init
// ---------------------------
void imuInit() {
  Wire1.begin();
  Serial.begin(115200);

  if (!bno.begin()) {
    Serial.println("No BNO055 detected on Wire1. Check wiring & address.");
    while (1);
  }
  delay(10);
}

// ---------------------------
// Return heading in degrees (int)
// ---------------------------
int getHeading() {
  imuUpdate();
  double heading = orientationData.orientation.x;

  int headingDeg = (int)round(heading);
  headingDeg = (headingDeg % 360 + 360) % 360;

  return headingDeg;
}

// ---------------------------
// Return linear acceleration (float values, m/s²)
// ---------------------------
AccelDataFloat getAcceleration() {
  sensors_event_t accelData;
  bno.getEvent(&accelData, Adafruit_BNO055::VECTOR_LINEARACCEL);

  AccelDataFloat result;
  result.x = accelData.acceleration.x;
  result.y = accelData.acceleration.y;
  result.z = accelData.acceleration.z;
  return result;
}

// ---------------------------
// Return acceleration magnitude (float, raw)
// ---------------------------
float getAccelerationMagnitude() {
  AccelDataFloat acc = getAcceleration();
  float mag = sqrt(acc.x * acc.x +
                   acc.y * acc.y);

  // optional debug
  Serial2.print("Accel mag: ");
  Serial2.println(mag, 3); // 3 decimal places

  return mag;
}

// ---------------------------
// Update orientation
// ---------------------------
void imuUpdate() {
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);
  delay(BNO055_SAMPLERATE_DELAY_MS);
}

// ---------------------------
// Debug print heading
// ---------------------------
void printEvent(sensors_event_t* event) {
  if (event->type == SENSOR_TYPE_ORIENTATION) {
    int headingDeg = getHeading();
    Serial.print("Heading: ");
    Serial.println(headingDeg);
  }
}
