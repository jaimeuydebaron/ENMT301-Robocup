#include <Wire.h>
#include <Adafruit_TCS34725.h>


#include "colour_sensor.h"

#define COLOUR_TOLERANCE 10 // Tolerance for colours being the same, need to change

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

colour_sensor_reading_t currentColourReading;
colour_sensor_reading_t baseReading;

uint16_t initial_clear, initial_red, initial_green, initial_blue;

float initial_r, initial_g, initial_b;

uint16_t clear, red, green, blue;

float r, g, b;

bool homebase_detected = false;



void initColourSensor() 
{
  Serial.begin(9600);
  Wire1.begin();
  Serial.println("Color View Test!");


  if (tcs.begin(TCS34725_ADDRESS, &Wire1)) {
    Serial.println("Found sensor");
    getInitColourSensor();

  } else {
    Serial.println("No TCS34725 found ... check your connections");
    while (1); // halt!
  }
}

void getInitColourSensor()
{
  tcs.setInterrupt(false);      // turn on LED

  delay(1000);  // takes 50ms to read 
  
  tcs.getRawData(&red, &green, &blue, &clear);

  tcs.setInterrupt(true);  // turn off LED

  uint32_t sum = clear;

  r = red; r /= sum;
  g = green; g /= sum;
  b = blue; b /= sum;
  r *= 256; g *= 256; b *= 256;

  baseReading.red = (int)r;
  baseReading.green = (int)g;
  baseReading.blue = (int)b;
  baseReading.clear = clear;
}

void getColourSensor() 
{

  tcs.setInterrupt(false);      // turn on LED

  delay(1000);  // takes 50ms to read 
  
  tcs.getRawData(&red, &green, &blue, &clear);

  tcs.setInterrupt(true);  // turn off LED


  // Figure out some basic hex code for visualization
  uint32_t sum = clear;

  r = red; r /= sum;
  g = green; g /= sum;
  b = blue; b /= sum;
  r *= 256; g *= 256; b *= 256;

  currentColourReading.red = (int)r;
  currentColourReading.green = (int)g;
  currentColourReading.blue = (int)b;
  currentColourReading.clear = clear;
  isHomeBase();
  Serial.print("\n");
  
  Serial.print("RED:\t"); Serial.print(currentColourReading.red, HEX);
  Serial.print("\tGREEN:\t"); Serial.print(currentColourReading.green, HEX);
  Serial.print("\tBLUE:\t"); Serial.print(currentColourReading.blue, HEX);
  Serial.println();
}

bool isHomeBase() 
{

  if (abs(baseReading.red - currentColourReading.red) < COLOUR_TOLERANCE && 
      abs(baseReading.green - currentColourReading.green) < COLOUR_TOLERANCE && 
      abs(baseReading.blue - currentColourReading.blue) < COLOUR_TOLERANCE) {


    homebase_detected = true;
    Serial.println("Home base detected");
  
  } else {
    homebase_detected = false;
    Serial.println("Home base not detected");
  }
  return homebase_detected;
}





