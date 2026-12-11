#include "UltrasonicSensors.h"
#include "Config.h"
#include <Arduino.h>
void UltrasonicSensors::begin() {
  pinMode(FRONT_TRIG_PIN, OUTPUT);
  pinMode(FRONT_ECHO_PIN, INPUT);
  pinMode(REAR_TRIG_PIN, OUTPUT);
  pinMode(REAR_ECHO_PIN, INPUT);
  digitalWrite(FRONT_TRIG_PIN, LOW);
  digitalWrite(REAR_TRIG_PIN, LOW);
}
DistanceReading UltrasonicSensors::measure(int trigger, int echo) {
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  unsigned long duration = pulseIn(echo, HIGH, 25000);
  float cm = duration * 0.0343F / 2.0F;
  bool valid = duration > 0 && cm >= 2 && cm <= 400;
  return {cm, valid, millis()};
}
void UltrasonicSensors::update() {
  if (millis() - lastMeasurementAt < 70)
    return;
  lastMeasurementAt = millis();
  if (measureFront)
    frontReading = measure(FRONT_TRIG_PIN, FRONT_ECHO_PIN);
  else
    rearReading = measure(REAR_TRIG_PIN, REAR_ECHO_PIN);
  measureFront = !measureFront;
}
