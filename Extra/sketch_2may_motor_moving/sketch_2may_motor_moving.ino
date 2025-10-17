#include <Servo.h>

Servo myservoA,myservoB;

void setup()
{   
  myservoA.attach(0);  // attaches the servo  to the servo object useing pin 3 // Right wheel
  myservoB.attach(1);  // attaches the servo  to the servo object useing pin 3 // Left wheel
}

void loop() 
{ 
  //   myservoA.writeMicroseconds(1050);      // sets the servo position full speed backward
//   myservoB.writeMicroseconds(1050);      // sets the servo position full speed backward
  myservoA.writeMicroseconds(1950);      // sets the servo position full speed forward
  myservoB.writeMicroseconds(1050);      // sets the servo position full speed forward
  //   // sets the servo position full speed forward
  // delay(1500);                           // waits for the servo to get there 
} 

// // Notes
//   myservoA.writeMicroseconds(1050);      // sets the servo position full speed backward
//   myservoB.writeMicroseconds(1050);      // sets the servo position full speed backward
// Wait for the servo to get there with delay()?:
// servoA is right wheel
// servoB is left wheel
// right biased currently, left spinning too fast - seems like resistance is too high on the right motor - not a current issue
// ask Julian what the speed numbers are