#include <Servo.h>

// your code is teets bro

Servo myservoA,myservoB,myservoC,myservoD;      // create servo object to control a servo

void setup()
{   
  myservoA.attach(7);  // attaches the servo  to the servo object useing pin 3
  myservoB.attach(8);  // attaches the servo  to the servo object useing pin 3
}

void loop() 
{ 
  myservoA.writeMicroseconds(1000);      // sets the servo position full speed backward
  myservoB.writeMicroseconds(1000);      // sets the servo position full speed backward
  delay(5000);                           // waits for the servo to get teetsed up
  myservoA.writeMicroseconds(2000);      // sets the servo position full speed forward
  myservoB.writeMicroseconds(2000);      // sets the servo position full speed forward
  delay(5000);                           // waits for the servo to get there 
} 