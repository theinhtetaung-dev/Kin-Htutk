#include <Wire.h>
TwoWire uno1Bus = TwoWire(0);
TwoWire uno2Bus = TwoWire(1);
void setup() {
  Serial.begin(115200);
  uno1Bus.begin(1, 41, 10000);
  uno2Bus.begin(38, 39, 10000);
  uno1Bus.setTimeOut(100);
  uno2Bus.setTimeOut(100);
  Serial.println(F("This test checks both external I2C buses without movement."));
}
void loop() {
  uno1Bus.beginTransmission(0x08);
  Serial.println(uno1Bus.endTransmission() == 0 ? F("Uno 1 ONLINE")
                                                : F("Uno 1 OFFLINE"));
  uno2Bus.beginTransmission(0x09);
  Serial.println(uno2Bus.endTransmission() == 0 ? F("Uno 2 ONLINE")
                                                : F("Uno 2 OFFLINE"));
  delay(1000);
}
