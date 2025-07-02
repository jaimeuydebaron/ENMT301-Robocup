#define mag_pin 26

void setup() {
  // put your setup code here, to run once:
  pinMode(mag_pin, OUTPUT);
  digitalWrite(mag_pin, LOW);
  serial_print("Electro mag start");

}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(mag_pin, HIGH);
  delay(10000);

  digitalWrite(mag_pin, LOW);
  delay(100);

}


