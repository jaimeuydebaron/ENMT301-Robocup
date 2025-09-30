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
  

  display.setTextSize(2);      // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0,0);     //
  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  
  // bool weightLeft = getWeightDetectedLeft();
  // bool weightRight = getWeightDetectedRight();
  // bool usingWeightOverride = getUsingWeightOverride();

  // if (weightLeft && weightRight) {
  //   display.println(F("BOTH"));
  // } else if (weightLeft) {
  //   display.println(F("LEFT"));
  // } else if (weightRight) {
  //   display.println(F("RIGHT"));
  // } else {
  //   display.println(F("NONE"));
  // }

  // if (usingWeightOverride) {
  //   display.println(F("ACTIVE"));
  // } else {
  //   display.println(F("INACTIVE"));
  // }

  // drive_state_t currentState = getCurrentDriveState();
  // if (currentState == STATE_FORWARD) {
  //   display.println(F("FWD"));
  // } else if (currentState == STATE_FORWARD_LEFT) {
  //   display.println(F("FWD L"));
  // } else if (currentState == STATE_FORWARD_RIGHT) {
  //   display.println(F("FWD R"));
  // } else if (currentState == STATE_TURN_LEFT) {
  //   display.println(F("TURN L"));
  // } else if (currentState == STATE_TURN_RIGHT) {
  //   display.println(F("TURN R"));
  // } else if (currentState == STATE_REVERSE) {
  //   display.println(F("REV"));
  // } else if (currentState == STATE_FULL_TURN_LEFT) {
  //   display.println(F("FULL L"));
  // } else if (currentState == STATE_FULL_TURN_RIGHT) {
  //   display.println(F("FULL R")); 
  // } else {
  //   display.println(F("ERR"));
  // }

  // bool obstacleAvoidance = getObstacleAvoidanceMode();
  // bool wallFollowing = getWallFollowingMode();

  // if (obstacleAvoidance) {
  //   display.println(F("OBSTACLE"));
  // } else if (wallFollowing) {
  //   display.println(F("WALL FOL"));
  // } 

  navigation_state_t currentNavState = getCurrentNavigationState();
  if (currentNavState == STATE_WALL_FOLLOW_LEFT) {
    display.println(F("WALL LEFT"));
  } else if (currentNavState == STATE_WALL_FOLLOW_RIGHT) {
    display.println(F("WALL RIGHT"));
  } else if (currentNavState == STATE_OBSTACLE_AVOIDANCE_LEFT) {
    display.println(F("OBSTACLE LEFT"));
  } else if (currentNavState == STATE_OBSTACLE_AVOIDANCE_RIGHT) {
    display.println(F("OBSTACLE RIGHT"));
  } else if (currentNavState == STATE_WEIGHT_OVERRIDE_LEFT) {
    display.println(F("WEIGHT LEFT"));
  } else if (currentNavState == STATE_WEIGHT_OVERRIDE_RIGHT) {
    display.println(F("WEIGHT RIGHT"));
  } else if (currentNavState == STATE_TURN_AROUND) {
    display.println(F("TURN AROUND"));
  } else if (currentNavState == STATE_CORRECTION) {
    display.println(F("CORRECTION"));
  } else if (currentNavState == STATE_RETURNING_TO_BASE) {
    display.println(F("RETURNING"));
  } else if (currentNavState == STATE_UNSTUCKING) {
    display.println(F("UNSTUCKING"));
  } else {
    display.println(F("IDLE"));
  }

  display.println(F("Turn Cnt:"));
  display.println(getTurnCount());

  display.display();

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

  // // Update the display with all the drawn content
  // display.display();
}