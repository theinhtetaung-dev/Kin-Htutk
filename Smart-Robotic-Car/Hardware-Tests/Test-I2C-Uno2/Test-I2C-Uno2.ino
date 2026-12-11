#include <Wire.h>
void receiveData(int count) {
  while (Wire.available())
    Wire.read();
}
void requestData() { Wire.write((uint8_t)0x09); }
void setup() {
  Wire.begin(0x09);
  Wire.onReceive(receiveData);
  Wire.onRequest(requestData);
}
void loop() {}
