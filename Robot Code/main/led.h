#ifndef LED_H
#define LED_H

#include <stdint.h>  // Make sure to include this for uint32_t

void initLED();

void resetLED();

void setGreen();

void setYellow();

void setRed();

#endif // LED_H