#include "Config.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <SoftwareSerial.h>
#include <Wire.h>

SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);
Adafruit_MPU6050 mpu;
unsigned long lastSendAt = 0;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(BT_BAUD);
  if (!mpu.begin()) {
    Serial.println(F("MPU6050 ERROR"));
    while (true)
      delay(100);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

void loop() {
  if (millis() - lastSendAt < SEND_INTERVAL_MS)
    return;
  lastSendAt = millis();
  sensors_event_t acceleration, gyro, temperature;
  mpu.getEvent(&acceleration, &gyro, &temperature);
  const float forwardAxis = acceleration.acceleration.x;
  const float steeringAxis = acceleration.acceleration.y;
  char command = 'S';
  float magnitude = 0;
  if (forwardAxis > GESTURE_THRESHOLD) {
    command = 'F';
    magnitude = forwardAxis;
  } else if (forwardAxis < -GESTURE_THRESHOLD) {
    command = 'B';
    magnitude = -forwardAxis;
  } else if (steeringAxis > GESTURE_THRESHOLD) {
    command = 'R';
    magnitude = steeringAxis;
  } else if (steeringAxis < -GESTURE_THRESHOLD) {
    command = 'L';
    magnitude = -steeringAxis;
  }
  const int speedValue =
      command == 'S'
          ? 0
          : constrain(map((int)(magnitude * 10), 20, 100, 0, 255), 0, 255);
  bluetooth.print(command);
  bluetooth.println(speedValue);
}
