#include "imu.h"
#include <math.h>  // for sqrt() and round()

uint16_t BNO055_SAMPLERATE_DELAY_MS = 10;
Adafruit_BNO055 bno(55, 0x28, &Wire1);

sensors_event_t orientationData;

// Moving average filter configuration
const int ACCEL_FILTER_SIZE = 25;  // Change this value to adjust filter size
float accelBufferX[ACCEL_FILTER_SIZE];
float accelBufferY[ACCEL_FILTER_SIZE];
float accelBufferZ[ACCEL_FILTER_SIZE];
int bufferIndex = 0;
bool bufferFilled = false;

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
  double xheading = orientationData.orientation.y; // Up/down for ramp
  double yheading = orientationData.orientation.x; // Left/right in general
  double zheading = orientationData.orientation.z;

  int xheadingDeg = (int)xheading;
  int yheadingDeg = (int)yheading;
  int zheadingDeg = (int)zheading;

  xheadingDeg = (xheadingDeg % 360 + 360) % 360;
  yheadingDeg = (yheadingDeg % 360 + 360) % 360;
  zheadingDeg = (zheadingDeg % 360 + 360) % 360;

  // Serial.print("X Heading: ");
  // Serial.println(xheadingDeg);
  // Serial.print("Y Heading: ");
  // Serial.println(yheadingDeg);
  // Serial.print("Z Heading: ");
  // Serial.println(zheadingDeg);

  return xheadingDeg; // x is for up down, left right is y
}


// ---------------------------
// Return acceleration magnitude (float, filtered)
// ---------------------------
float getAccelerationMagnitude() {
  sensors_event_t accelData;
  bno.getEvent(&accelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  
  // Add raw values to buffers
  accelBufferX[bufferIndex] = accelData.acceleration.x;
  accelBufferY[bufferIndex] = accelData.acceleration.y;
  accelBufferZ[bufferIndex] = accelData.acceleration.z;
  
  bufferIndex = (bufferIndex + 1) % ACCEL_FILTER_SIZE;
  
  if (!bufferFilled && bufferIndex == 0) {
    bufferFilled = true;
  }

  // Calculate moving averages for each axis
  float sumX = 0, sumY = 0, sumZ = 0;
  int count = bufferFilled ? ACCEL_FILTER_SIZE : bufferIndex;
  
  for (int i = 0; i < count; i++) {
    sumX += accelBufferX[i];
    sumY += accelBufferY[i];
    sumZ += accelBufferZ[i];
  }
  
  float filteredX = sumX / count;
  float filteredY = sumY / count;
  float filteredZ = sumZ / count;
  
  // Calculate magnitude from filtered components
  float filteredMag = sqrt(filteredX * filteredX + 
                          filteredY * filteredY + 
                          filteredZ * filteredZ);
  
  // Calculate raw magnitude for comparison
  float rawMag = sqrt(accelData.acceleration.x * accelData.acceleration.x +
                     accelData.acceleration.y * accelData.acceleration.y +
                     accelData.acceleration.z * accelData.acceleration.z);

  char buffer[150];
  snprintf(buffer, sizeof(buffer),
          "Raw mag: %.3f | X: %.3f | Y: %.3f | Z: %.3f ||| Filtered mag: %.3f | X: %.3f | Y: %.3f | Z: %.3f",
          rawMag,
          accelData.acceleration.x,
          accelData.acceleration.y,
          accelData.acceleration.z,
          filteredMag,
          filteredX,
          filteredY,
          filteredZ);
  Serial2.println(buffer);
  return filteredMag;
}

// ---------------------------
// Return values
// ---------------------------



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
