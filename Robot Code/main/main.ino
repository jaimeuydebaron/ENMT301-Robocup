
//main file
#include "VL53Module.h"

VL53Module vl53;

void setup() {
  // put your setup code here, to run once:
   vl53.begin();

}

void loop() {
  // put your main code here, to run repeatedly:
  vl53.update();

}
