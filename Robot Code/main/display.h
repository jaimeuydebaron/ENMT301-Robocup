#ifndef DISPLAY_H
#define DISPLAY_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

void displayInit();
void displayUpdate();
int getFrontDistance();
int getLeftDistance();
int getRightDistance();
#endif // DISPLAY_H