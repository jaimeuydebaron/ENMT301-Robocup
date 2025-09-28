/*************************************************************
digitalRead.ino
SparkFun SX1509 I/O Expander Example: digital in (digitalRead)
Jim Lindblom @ SparkFun Electronics
Original Creation Date: September 21, 2015
https://github.com/sparkfun/SparkFun_SX1509_Arduino_Library

This example demonstrates the SX1509's digitalRead
functionality. A pin can either be set as an INPUT or
INPUT_PULLUP. We'll attach an active-low button to an 
INPUT_PULLUP input, then whenever the button read's LOW, we'll
read the state of another INPUT pin.

After uploading the sketch, open your serial monitor and set 
it to 9600 baud.

Hardware Hookup:
	SX1509 Breakout ------ Arduino -------- Breadboard
	      GND -------------- GND
	      3V3 -------------- 3.3V
		  SDA ------------ SDA (A4)
		  SCL ------------ SCL (A5)
		  0 ---------------------------------]BTN[----GND
		  8 -----------------------------Jumper (GND or 3.3V)

Development environment specifics:
	IDE: Arduino 1.6.5
	Hardware Platform: Arduino Uno
	SX1509 Breakout Version: v2.0

This code is beerware; if you see me (or any other SparkFun 
employee) at the local, and you've found our code helpful, 
please buy us a round!

Distributed as-is; no warranty is given.
*************************************************************/

// #include <Wire.h> // Include the I2C library (required)
// #include <SparkFunSX1509.h> // Include SX1509 library

// // SX1509 I2C address (set by ADDR1 and ADDR0 (00 by default):
// const byte SX1509_ADDRESS = 0x3E;  // SX1509 I2C address
// SX1509 limit_switch_io; // Create an SX1509 object to be used throughout

// // SX1509 Pins:
// const byte SX1509_AIO0 = 0; 
// const byte SX1509_AIO1 = 1; 
// const byte SX1509_AIO2 = 2; 
// const byte SX1509_AIO3 = 3; 
// const byte SX1509_AIO4 = 4; 
// const byte SX1509_AIO5 = 5; 
// const byte SX1509_AIO6 = 6; 
// const byte SX1509_AIO7 = 7; 
// const byte SX1509_AIO8 = 8; 
// const byte SX1509_AIO9 = 9; 
// const byte SX1509_AIO10 = 10; 
// const byte SX1509_AIO11 = 11; 
// const byte SX1509_AIO12 = 12; 
// const byte SX1509_AIO13 = 13; 
// const byte SX1509_AIO14 = 14; 
// const byte SX1509_AIO15 = 15; 

// bool bAIO0; // Variable to hold the state of the AIO6 pin

// void initLimitSwitch() 
// {
//   // Serial is used in this example to display the input value
//   // of the SX1509_INPUT_PIN input:
//   Serial.begin(9600);
//   // Call limit_switch_io.begin(<address>) to initialize the SX1509. If it
//   // successfully communicates, it'll return 1.
//   if (!limit_switch_io.begin(SX1509_ADDRESS))
//   {
//     Serial.println("Failed to communicate.");
//     while (1) ;
//   }

//   // use io.pinMode(<pin>, <mode>) to set input pins as either 
//   // INPUT or INPUT_PULLUP. Set up a floating (or jumpered to 
//   // either GND or 3.3V) pin to an INPUT:
//   limit_switch_io.pinMode(SX1509_AIO0, INPUT);
// }

#include <Wire.h> // Include the I2C library (required)
// #include <SparkFunSX1509.h> // Include SX1509 library


int sensorValue; // Variable to hold the state of the AIO6 pin

void readLimitSwitch() 
{
  sensorValue = digitalRead(21); // Read the value from the sensor
//   Serial.print("\nLimit Switch State: ");
//   Serial.println(sensorValue); // Print the value to the Serial Monitor
}

bool isLimitSwitchedClosed() 
{

  return sensorValue == LOW;
}