#include "Config.h"
#include <SoftwareSerial.h>
#include <Wire.h>

SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);
long xOffset = 0, yOffset = 0;
float filteredX = 0, filteredY = 0;
char panCommand = 'S', tiltCommand = 's';
unsigned long lastSendAt = 0;

bool readAcceleration(int16_t &x, int16_t &y) {
  Wire.beginTransmission(MPU_ADDRESS);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0)
    return false;
  if (Wire.requestFrom(MPU_ADDRESS, (uint8_t)6, (uint8_t) true) != 6)
    return false;
  x = (Wire.read() << 8) | Wire.read();
  y = (Wire.read() << 8) | Wire.read();
  Wire.read();
  Wire.read();
  return true;
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  bluetooth.begin(9600);
  Wire.beginTransmission(MPU_ADDRESS);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  long totalX = 0, totalY = 0;
  int samples = 0;
  while (samples < CALIBRATION_SAMPLES) {
    int16_t x, y;
    if (readAcceleration(x, y)) {
      totalX += x;
      totalY += y;
      samples++;
    }
    delay(10);
  }
  xOffset = totalX / CALIBRATION_SAMPLES;
  yOffset = totalY / CALIBRATION_SAMPLES;
}

void loop() {
  int16_t x, y;
  if (!readAcceleration(x, y)) {
    panCommand = 'S';
    tiltCommand = 's';
  } else {
    filteredX = 0.7F * filteredX + 0.3F * ((long)x - xOffset);
    filteredY = 0.7F * filteredY + 0.3F * ((long)y - yOffset);
    if (filteredX > MOVE_THRESHOLD)
      panCommand = 'I';
    else if (filteredX < -MOVE_THRESHOLD)
      panCommand = 'D';
    else if (abs(filteredX) < STOP_THRESHOLD)
      panCommand = 'S';
    if (filteredY > MOVE_THRESHOLD)
      tiltCommand = 'U';
    else if (filteredY < -MOVE_THRESHOLD)
      tiltCommand = 'd';
    else if (abs(filteredY) < STOP_THRESHOLD)
      tiltCommand = 's';
  }
  if (millis() - lastSendAt >= SEND_INTERVAL_MS) {
    lastSendAt = millis();
    bluetooth.write(panCommand);
    bluetooth.write(tiltCommand);
    bluetooth.write('\n');
  }
}
