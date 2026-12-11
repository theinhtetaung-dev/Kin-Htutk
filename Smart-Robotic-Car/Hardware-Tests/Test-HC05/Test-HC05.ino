#include <SoftwareSerial.h>
SoftwareSerial bluetooth(2, 3);
void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  Serial.println(F("HC-05 bridge ready"));
}
void loop() {
  while (bluetooth.available())
    Serial.write(bluetooth.read());
  while (Serial.available())
    bluetooth.write(Serial.read());
}
