#include <Wire.h>
#include <Adafruit_TCS34725.h>

#include "colour_sensor.h"

#define COLOUR_TOLERANCE 10 // Tolerance for colours being the same, need to change

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

uint16_t initial_clear, initial_red, initial_green, initial_blue;
uint16_t initial_sum = initial_clear;
float initial_r, initial_g, initial_b;

uint16_t clear, red, green, blue;
uint16_t sum = clear;
float r, g, b;

bool homebase_detected = false;



void initColourSensor() 
{
  Serial.begin(115200);
  Wire1.begin();
  Serial.println("Color View Test!");

  if (tcs.begin(TCS34725_ADDRESS, &Wire1)) 
  {
    Serial.println("Found sensor");
  } else 
  {
    Serial.println("No TCS34725 found ... check your connections");
    while (1); // halt!
  }
}

void getInitialColourSensor() 
{
  tcs.setInterrupt(false);      // turn on LED

  delay(60);  // takes 50ms to read 
  
  tcs.getRawData(&initial_red, &initial_green, &initial_blue, &initial_clear);

  tcs.setInterrupt(true);  // turn off LED
  

  r = initial_red; r /= initial_sum;
  g = initial_green; g /= initial_sum;
  b = initial_blue; b /= initial_sum;
  initial_red *= 256; initial_green *= 256; initial_blue *= 256;
  
  // initial_r = (float)initial_red / initial_sum * 256;
  // initial_g = (float)initial_green / initial_sum * 256;
  // initial_b = (float)initial_blue / initial_sum * 256;
  Serial.print("\n");
  Serial.print("INITIAL_RED:\t"); Serial.print((int)initial_r, HEX);
  Serial.print("\tINITIAL_GREEN:\t"); Serial.print((int)initial_g, HEX);
  Serial.print("\tINITIAL_BLUE:\t"); Serial.print((int)initial_b, HEX);
  Serial.println();
}

void getColourSensor() 
{

  tcs.setInterrupt(false);      // turn on LED

  delay(60);  // takes 50ms to read 
  
  tcs.getRawData(&red, &green, &blue, &clear);

  tcs.setInterrupt(true);  // turn off LED
  
//   Serial.print("C:\t"); Serial.print(clear);
//   Serial.print("\tR:\t"); Serial.print(red);
//   Serial.print("\tG:\t"); Serial.print(green);
//   Serial.print("\tB:\t"); Serial.print(blue);

  // Figure out some basic hex code for visualization

  r = red; r /= sum;
  g = green; g /= sum;
  b = blue; b /= sum;
  r *= 256; g *= 256; b *= 256;
  Serial.print("\n");
  Serial.print("RED:\t"); Serial.print((int)r, HEX);
  Serial.print("\tGREEN:\t"); Serial.print((int)g, HEX);
  Serial.print("\tBLUE:\t"); Serial.print((int)b, HEX);
  // Serial.print((int)r, HEX); Serial.print((int)g, HEX); Serial.print((int)b, HEX);
  Serial.println();
}

void compareColourSensor()
{
    getColourSensor();
    if (abs(initial_r - r) < COLOUR_TOLERANCE && abs(initial_g - g) < COLOUR_TOLERANCE && abs(initial_b - b) < COLOUR_TOLERANCE) 
    {
        homebase_detected = true;
        // Serial.println("HOMEBASE DETECTED!");
    } else {
        homebase_detected = false;
        // Serial.println("HOMEBASE NOT DETECTED!");
    }
}

bool getHomeBaseDetection () {
    return homebase_detected;
}


