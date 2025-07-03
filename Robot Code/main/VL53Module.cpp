#include "VL53Module.h"

VL53Module::VL53Module() {}

void VL53Module::begin() {
  myservoA.attach(0);  // Right wheel
  myservoB.attach(1);  // Left wheel

  Serial.begin(115200);
  io.begin(SX1509_ADDRESS);

  Wire.begin();
  Wire.setClock(400000);

  // Reset sensors
  for (uint8_t i = 0; i < sensorCount; i++) {
    io.pinMode(xshutPinsL0[i], OUTPUT);
    io.digitalWrite(xshutPinsL0[i], LOW);
    io.pinMode(xshutPinsL1[i], OUTPUT);
    io.digitalWrite(xshutPinsL1[i], LOW);
  }

  // Init VL53L0X sensors
  for (uint8_t i = 0; i < sensorCount; i++) {
    io.digitalWrite(xshutPinsL0[i], HIGH);
    delay(10);

    sensorsL0[i].setTimeout(500);
    if (!sensorsL0[i].init()) {
      Serial.print("Failed to detect sensor L0 ");
      Serial.println(i);
      while (1);
    }
    sensorsL0[i].setAddress(VL53L0X_ADDRESS_START + i);
    sensorsL0[i].startContinuous(50);
  }

  // Init VL53L1X sensors
  for (uint8_t i = 0; i < sensorCount; i++) {
    io.digitalWrite(xshutPinsL1[i], HIGH);
    delay(10);

    sensorsL1[i].setTimeout(500);
    if (!sensorsL1[i].init()) {
      Serial.print("Failed to detect sensor L1 ");
      Serial.println(i);
      while (1);
    }
    sensorsL1[i].setAddress(VL53L1X_ADDRESS_START + i);
    sensorsL1[i].startContinuous(50);
  }
}

void VL53Module::update() {
  int rightSensor = sensorsL1[0].readRangeContinuousMillimeters();
  int rightMidSensor = sensorsL0[0].readRangeContinuousMillimeters();
  int leftMidSensor = sensorsL0[1].readRangeContinuousMillimeters();
  int leftSensor = sensorsL1[1].readRangeContinuousMillimeters();

  Serial.print("TRUE RIGHT: ");
  Serial.print(rightSensor);
  Serial.print("TRUE RIGHT MID: ");
  Serial.print(rightMidSensor);
  Serial.print("TRUE LEFT MID: ");
  Serial.print(leftMidSensor);
  Serial.print("TRUE LEFT: ");
  Serial.println(leftSensor);

  //bool obstacleRight = (rightSensor < 300 && rightSensor > 100);
  //bool obstacleLeft = (leftSensor < 300 && leftSensor > 100);

  //servo value of 1050 is forward 
  //servo value of 1950 is backwards

  // variables in mm

  bool obstacleRight = (rightSensor < 300) || (rightMidSensor < 300);
  bool obstacleLeft = (leftSensor > 300) || (leftMidSensor < 300);

  if (!obstacleRight && !obstacleLeft) {
   
    myservoA.writeMicroseconds(1050);  
    myservoB.writeMicroseconds(1050); 

  } else if (obstacleLeft && !obstacleRight) {
   
    myservoA.writeMicroseconds(1950);  
    myservoB.writeMicroseconds(1050);  
  }
  else if (obstacleRight && !obstacleLeft) {
   
    myservoA.writeMicroseconds(1050);  
    myservoB.writeMicroseconds(1950); 


  } else if (obstacleLeft && obstacleRight) {

    myservoA.writeMicroseconds(1950); 
    myservoB.writeMicroseconds(1950);  

  } else {
 
    myservoA.writeMicroseconds(0);
    myservoB.writeMicroseconds(0);
  }

  Serial.println();
}
