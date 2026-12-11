#include <Wire.h>
void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
}
void loop() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) || Wire.requestFrom(0x68, 6) != 6) {
    Serial.println(F("MPU ERROR"));
    delay(500);
    return;
  }
  int16_t x = Wire.read() << 8 | Wire.read(),
          y = Wire.read() << 8 | Wire.read(),
          z = Wire.read() << 8 | Wire.read();
  Serial.print(x);
  Serial.print(',');
  Serial.print(y);
  Serial.print(',');
  Serial.println(z);
  delay(200);
}
