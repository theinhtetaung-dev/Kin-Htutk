#include <Wire.h>

TwoWire uno1Bus = TwoWire(0);
TwoWire uno2Bus = TwoWire(1);

void checkDevice(TwoWire &bus, uint8_t address, const char *deviceName) {
  bus.beginTransmission(address);
  uint8_t error = bus.endTransmission(true);

  Serial.print(deviceName);
  Serial.print(F(" at 0x"));
  if (address < 0x10) {
    Serial.print('0');
  }
  Serial.print(address, HEX);
  Serial.print(F(": "));

  if (error == 0) {
    Serial.println(F("FOUND"));
  } else {
    Serial.print(F("ERROR "));
    Serial.println(error);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  uno1Bus.begin(1, 41, 10000);
  uno2Bus.begin(38, 39, 10000);

  uno1Bus.setTimeOut(100);
  uno2Bus.setTimeOut(100);

  Serial.println(F("Two I2C buses started"));
}

void loop() {
  checkDevice(uno1Bus, 0x08, "Uno 1");
  checkDevice(uno1Bus, 0x09, "Bus 1 alternate");
  checkDevice(uno2Bus, 0x08, "Bus 2 alternate");
  checkDevice(uno2Bus, 0x09, "Uno 2");

  Serial.println();
  delay(2000);
}
