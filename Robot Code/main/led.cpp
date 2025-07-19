#include <Arduino.h>
#include <Wire.h>
#include "task_navigation.h"
#include "led.h"

const uint LED_RED = 100;
const uint LED_YELLOW = 100;
const uint LED_GREEN = 100;

void initLED() {
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, LOW);
}

void setLEDs() {
    // Turn all LEDs off first
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_GREEN, HIGH);
}

