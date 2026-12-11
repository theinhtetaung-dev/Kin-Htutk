#include <Wire.h>
TwoWire uno1Bus = TwoWire(0);
TwoWire uno2Bus = TwoWire(1);
unsigned long lastBeat = 0;
void setup() {
  Serial.begin(115200);
  uno1Bus.begin(1, 41, 10000);
  uno2Bus.begin(38, 39, 10000);
  uno1Bus.setTimeOut(100);
  uno2Bus.setTimeOut(100);
  pinMode(42, OUTPUT);
  pinMode(47, INPUT);
  pinMode(21, OUTPUT);
  pinMode(14, INPUT);
  Serial.println(
      F("FULL INTEGRATION MONITOR: actuator movement remains disabled."));
}
void loop() {
  if (millis() - lastBeat < 500)
    return;
  lastBeat = millis();
  uno1Bus.beginTransmission(0x08);
  Serial.print(uno1Bus.endTransmission() == 0 ? F("Uno 1 OK ")
                                              : F("Uno 1 FAIL "));
  uno2Bus.beginTransmission(0x09);
  Serial.print(uno2Bus.endTransmission() == 0 ? F("Uno 2 OK ")
                                              : F("Uno 2 FAIL "));
  Serial.println(F("No movement commands sent"));
}
