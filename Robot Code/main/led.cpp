#include <FastLED.h>
#include "task_navigation.h"

// How many leds in your strip?
#define NUM_LEDS 64 

// For led chips like Neopixels, which have a data line, ground, and power, you just
// need to define DATA_PIN.  For led chipsets that are SPI based (four wires - data, clock,
// ground, and power), like the LPD8806, define both DATA_PIN and CLOCK_PIN
#define DATA_PIN 29
// #define CLOCK_PIN 13

// Define the array of leds
CRGB leds[NUM_LEDS];

void initLED() { 
	Serial.begin(57600);
	Serial.println("resetting");
	FastLED.addLeds<WS2812,DATA_PIN,RGB>(leds,NUM_LEDS);
	FastLED.setBrightness(84);
}

// void updateLED() {
// 	bool weightDetected = getWeightDetected();
// 	if (weightDetected) {
// 		// Set all LEDs to red
// 		fill_solid(leds, NUM_LEDS, CRGB::Red);
// 	} else {
// 		// Set all LEDs to green
// 		fill_solid(leds, NUM_LEDS, CRGB::Green);
// 	}
// 	FastLED.show();
// }

// void fadeall() { for(int i = 0; i < NUM_LEDS; i++) { leds[i].nscale8(250); } }

// void updateLED() { 
// 	bool weightDetected = getWeightDetected();
// 	static uint8_t hue = 0;
// 	if (!weightDetected) {
// 		// First slide the led in one direction
// 		for(int i = 0; i < NUM_LEDS; i++) {
// 			// Set the i'th led to red 
// 			leds[i] = CHSV(0, 255, 255);  // hue=0 = red, full saturation, full brightness
// 			// Show the leds
// 			FastLED.show(); 
// 			// now that we've shown the leds, reset the i'th led to black
// 			// leds[i] = CRGB::Black;
// 			// fadeall();
// 			// Wait a little bit before we loop around and do it again
// 			delay(10);
// 		}
// 	}

// 	if (weightDetected) {
// 		// Now go in the other direction.  
// 		for(int i = (NUM_LEDS)-1; i >= 0; i--) {
// 			// Set the i'th led to red 
// 			leds[i] = CHSV(0, 255, 0);
// 			// Show the leds
// 			FastLED.show();
// 			// now that we've shown the leds, reset the i'th led to black
// 			// leds[i] = CRGB::Black;
// 			// fadeall();
// 			// Wait a little bit before we loop around and do it again
// 			delay(10);
// 		}
// 	}

// // Set LEDs to red if weightDetected = true, else green
// }

void set_led_red() {
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
}

void set_led_green() {
    fill_solid(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
}

// void updateLED() { 
    //bool weightDetected = getWeightDetected();

   // if (!weightDetected) {
        // Chase green left to right
        //for (int i = 0; i < NUM_LEDS; i++) {
			//set_led_red();
            // leds[i] = CRGB::Green;
            // FastLED.show();
            // leds[i] = CRGB::Black;  // clear for chase effect
            //delay(50);
       // }
    //} else {
        // Chase red right to left
        //for (int i = NUM_LEDS - 1; i >= 0; i--) {
			//set_led_green();
			// leds[i] = CRGB::Red;
            // FastLED.show();
            // leds[i] = CRGB::Black;  // clear for chase effect
            //delay(50);
       // }
  //  }
//}

// #include <FastLED.h>

// // How many leds in your strip?
// #define NUM_LEDS 64

// // For led chips like Neopixels, which have a data line, ground, and power, you just
// // need to define DATA_PIN.  For led chipsets that are SPI based (four wires - data, clock,
// // ground, and power), like the LPD8806, define both DATA_PIN and CLOCK_PIN
// #define DATA_PIN 1

// // Define the array of leds
// CRGB leds[NUM_LEDS];
// const int HALF = NUM_LEDS / 2;

// void setup_led() {
//     Serial.begin(57600);
//     Serial.println("resetting");
//     FastLED.addLeds<WS2812,DATA_PIN,BGR>(leds,NUM_LEDS);
//     FastLED.setBrightness(84);

//     fill_solid(leds, NUM_LEDS, CRGB::Purple);
//     FastLED.show();  // Send the color data to the LEDs
// }

// // Turn indication: left side red, right side green
// void set_led_turning_left_90() {
//   fill_solid(leds,              HALF,             CRGB::Red);   // left half
//   fill_solid(leds + HALF,       NUM_LEDS - HALF,  CRGB::Blue); // right half
//   FastLED.show();
// }

// // Turn indication: right side red, left side green
// void set_led_turning_right_90() {
//   fill_solid(leds,              HALF,             CRGB::Blue); // left half
//   fill_solid(leds + HALF,       NUM_LEDS - HALF,  CRGB::Red);   // right half
//   FastLED.show();
// }

// void set_led_turning_left_45() {
//   fill_solid(leds,              HALF,             CRGB::Red);   // left half
//   fill_solid(leds + HALF,       NUM_LEDS - HALF,  CRGB::Green); // right half
//   FastLED.show();
// }

// // Turn indication: right side red, left side green
// void set_led_turning_right_45() {
//   fill_solid(leds,              HALF,             CRGB::Green); // left half
//   fill_solid(leds + HALF,       NUM_LEDS - HALF,  CRGB::Red);   // right half
//   FastLED.show();
// }

// void set_led_red() {
//     fill_solid(leds, NUM_LEDS, CRGB::Red);
//     FastLED.show();
// }

// void set_led_green() {
//     fill_solid(leds, NUM_LEDS, CRGB::Green);
//     FastLED.show();
// }

// void set_led_blue() {
//     fill_solid(leds, NUM_LEDS, CRGB::Blue);
//     FastLED.show();
// }

// void set_led_purple() {
//     fill_solid(leds, NUM_LEDS, CRGB::Purple);
//     FastLED.show();
// }

// void set_led_yellow() {
//     fill_solid(leds, NUM_LEDS, CRGB::Yellow);
//     FastLED.show();
// }

// void set_led_orange() {
//     fill_solid(leds, NUM_LEDS, CRGB::Orange);
//     FastLED.show();
// }

// void set_led_cyan() {
//     fill_solid(leds, NUM_LEDS, CRGB::Cyan);
//     FastLED.show();
// }

// void set_led_magenta() {
//     fill_solid(leds, NUM_LEDS, CRGB::Magenta);
//     FastLED.show();
// }

// void set_led_white() {
//     fill_solid(leds, NUM_LEDS, CRGB::White);
//     FastLED.show();
// }

// void set_led_pink() {
//     fill_solid(leds, NUM_LEDS, CRGB::Pink);
//     FastLED.show();
// }

// void set_led_aqua() {
//     fill_solid(leds, NUM_LEDS, CRGB::Aqua);
//     FastLED.show();
// }

// void set_led_lime() {
//     fill_solid(leds, NUM_LEDS, CRGB::Lime);
//     FastLED.show();
// }

// void led_color_test() {
//   fill_solid(leds, NUM_LEDS, CRGB::Red);    FastLED.show(); delay(800);
//   fill_solid(leds, NUM_LEDS, CRGB::Green);  FastLED.show(); delay(800);
//   fill_solid(leds, NUM_LEDS, CRGB::Blue);   FastLED.show(); delay(800);
// }


