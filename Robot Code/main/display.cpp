#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "display.h"
#include "sensor.h"
#include "task_navigation.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, -1);

void displayInit() {
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.

  display.clearDisplay();
  

  display.setTextSize(3);      // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0,0);     //
  display.println(F("SW3 to BEGIN!"));
  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  display.display();
}

void displayStart() {
  display.clearDisplay();
  

  display.setTextSize(3);      // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0,0);     //
  display.println(F("Starting..."));
  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  display.display();
}

int getFrontDistance() {
  return sensorReading.rightMidSensor;
}

int getLeftDistance() {
  return sensorReading.leftSensor;
}

int getRightDistance() {
  return sensorReading.rightSensor;
}

void displayUpdate() {
  display.clearDisplay();
  

  display.setTextSize(3);      // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0,0);     //
  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  //bool weightDetected = getWeightDetected();
  //bool isTurning = getTurning();

  //display.print(F("Weight: "));
  //display.println(weightDetected ? F("Y") : F("N"));

  //display.print(F("Turn: "));
  //display.println(isTurning ? F("Y") : F("N"));

  // // Display static text
  // display.println(F("ENMT301 RoboCup"));
  // display.println(F("Distance Sensors:"));
  
  // // Display distance sensor readings
  // display.print(F("Front: "));
  // display.print(getFrontDistance());
  // display.println(F(" mm"));
  
  // display.print(F("Left: "));
  // display.print(getLeftDistance());
  // display.println(F(" mm"));
  
  // display.print(F("Right: "));
  // display.print(getRightDistance());
  // display.println(F(" mm"));

  // Update the display with all the drawn content
  display.display();
}