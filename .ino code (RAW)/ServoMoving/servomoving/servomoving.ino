#include <Servo.h>

Servo collectionServo;

void setup()
{   
    collectionServo.attach(8);
    delay(3000);                                 
    collectionServo.writeMicroseconds(3500);
    delay(3000);                                 
    // collectionServo.writeMicroseconds(3000);  
}

void loop() {
    // collectionServo.writeMicroseconds(1000);  
    // delay(3000);                                 
    // collectionServo.writeMicroseconds(0);      
    // delay(100000);                                
} 

void collectionServoReset() {

}