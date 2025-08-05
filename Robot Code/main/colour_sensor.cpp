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

bool getColourSensor() {
  static unsigned long lastRequestTime = 0;
  static bool readingInProgress = false;

  if (!readingInProgress) {
    tcs.setInterrupt(false);  // Turn on LED
    lastRequestTime = millis();
    readingInProgress = true;
    return false;  // Start read — not ready yet
  }

  if (millis() - lastRequestTime >= 60) {  // Enough time has passed (sensor needs ~50ms)
    tcs.getRawData(&red, &green, &blue, &clear);
    tcs.setInterrupt(true);  // Turn off LED

    // Normalize
    uint32_t sum = clear;
    if (sum == 0) sum = 1;  // prevent divide by zero

    r = red; r /= sum;
    g = green; g /= sum;
    b = blue; b /= sum;
    r *= 256; g *= 256; b *= 256;

    currentColourReading.red = (int)r;
    currentColourReading.green = (int)g;
    currentColourReading.blue = (int)b;
    currentColourReading.clear = clear;

    readingInProgress = false;

    Serial.print("Raw: R="); Serial.print(red);
    Serial.print(" G="); Serial.print(green);
    Serial.print(" B="); Serial.print(blue);
    Serial.print(" C="); Serial.println(clear);

    Serial.print("Normalized RGB: ");
    Serial.print(currentColourReading.red, HEX); Serial.print(" ");
    Serial.print(currentColourReading.green, HEX); Serial.print(" ");
    Serial.println(currentColourReading.blue, HEX);

    return true;  // Reading ready
  }

  return false;  // Still waiting
}

#include <math.h>

bool isHomeBase() 
{
  int dr = baseReading.red - currentColourReading.red;
  int dg = baseReading.green - currentColourReading.green;
  int db = baseReading.blue - currentColourReading.blue;

  float distance = sqrt(dr*dr + dg*dg + db*db);

  Serial.print("RGB Distance: ");
  Serial.println(distance);

  if (distance < COLOUR_TOLERANCE) {
    homebase_detected = true;
    Serial.println("Home base detected");
  } else {
    homebase_detected = false;
    Serial.println("Home base not detected");
  }

  return homebase_detected;
}





