#include "imu.h"

uint16_t BNO055_SAMPLERATE_DELAY_MS = 100;
Adafruit_BNO055 bno(55, 0x28, &Wire1);

void imuInit() {
  Wire1.begin();
  Serial.begin(115200);

  if (!bno.begin()) {
    Serial.println("No BNO055 detected on Wire1. Check wiring & address.");
    while (1);
  }
  delay(1000);
}

void imuUpdate() {
  sensors_event_t orientationData , angVelocityData , linearAccelData, 
                  magnetometerData, accelerometerData, gravityData;

  bno.getEvent(&orientationData,   Adafruit_BNO055::VECTOR_EULER);
  bno.getEvent(&angVelocityData,   Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno.getEvent(&linearAccelData,   Adafruit_BNO055::VECTOR_LINEARACCEL);
  bno.getEvent(&magnetometerData,  Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno.getEvent(&accelerometerData, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&gravityData,       Adafruit_BNO055::VECTOR_GRAVITY);

  printEvent(&orientationData);
  printEvent(&angVelocityData);
  printEvent(&linearAccelData);
  printEvent(&magnetometerData);
  printEvent(&accelerometerData);
  printEvent(&gravityData);

  int8_t boardTemp = bno.getTemp();
  Serial.print(F("\nTemperature: "));
  Serial.println(boardTemp);

  uint8_t system, gyro, accel, mag = 0;
  bno.getCalibration(&system, &gyro, &accel, &mag);
  Serial.print("\nCalibration: Sys=");
  Serial.print(system);
  Serial.print(" Gyro=");
  Serial.print(gyro);
  Serial.print(" Accel=");
  Serial.print(accel);
  Serial.print(" Mag=");
  Serial.println(mag);

  Serial.println("--");
  delay(BNO055_SAMPLERATE_DELAY_MS);
}

void printEvent(sensors_event_t* event) {
  double x = -1000000, y = -1000000, z = -1000000;

  if (event->type == SENSOR_TYPE_ACCELEROMETER) {
    Serial.print("Accl:");
    x = event->acceleration.x; y = event->acceleration.y; z = event->acceleration.z;
  } else if (event->type == SENSOR_TYPE_ORIENTATION) {
    Serial.print("Orient:");
    x = event->orientation.x; y = event->orientation.y; z = event->orientation.z;
  } else if (event->type == SENSOR_TYPE_MAGNETIC_FIELD) {
    Serial.print("Mag:");
    x = event->magnetic.x; y = event->magnetic.y; z = event->magnetic.z;
  } else if (event->type == SENSOR_TYPE_GYROSCOPE) {
    Serial.print("Gyro:");
    x = event->gyro.x; y = event->gyro.y; z = event->gyro.z;
  } else if (event->type == SENSOR_TYPE_ROTATION_VECTOR) {
    Serial.print("Rot:");
    x = event->gyro.x; y = event->gyro.y; z = event->gyro.z;
  } else if (event->type == SENSOR_TYPE_LINEAR_ACCELERATION) {
    Serial.print("Linear:");
    x = event->acceleration.x; y = event->acceleration.y; z = event->acceleration.z;
  } else if (event->type == SENSOR_TYPE_GRAVITY) {
    Serial.print("Gravity:");
    x = event->acceleration.x; y = event->acceleration.y; z = event->acceleration.z;
  } else {
    Serial.print("Unk:");
  }

  Serial.print("\tx= "); Serial.print(x);
  Serial.print(" |\ty= "); Serial.print(y);
  Serial.print(" |\tz= "); Serial.println(z);
}
