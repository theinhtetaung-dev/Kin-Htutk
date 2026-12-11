#include <Arduino.h>
#include "ServoControl.h"
#include "Config.h"
void ServoControl::begin() {
  servos[0].attach(SERVO_1_PIN, SERVO_MIN_US, SERVO_MAX_US);
  servos[1].attach(SERVO_2_PIN, SERVO_MIN_US, SERVO_MAX_US);
  servos[2].attach(SERVO_3_PIN, SERVO_MIN_US, SERVO_MAX_US);
  home();
  lastStepAt = millis();
}
int ServoControl::pulseFor(int angle, bool inverted) {
  angle = constrain(angle, 0, 180);
  if (inverted)
    angle = 180 - angle;
  return map(angle, 0, 180, SERVO_MIN_US, SERVO_MAX_US);
}
void ServoControl::writeAngles() {
  int lower = min(panAngle, 180), upper = max(0, panAngle - 180);
  servos[0].writeMicroseconds(pulseFor(lower, SERVO_1_INVERTED));
  servos[1].writeMicroseconds(pulseFor(upper, SERVO_2_INVERTED));
  servos[2].writeMicroseconds(pulseFor(tiltAngle, SERVO_3_INVERTED));
}
void ServoControl::home() {
  panAngle = PAN_HOME;
  tiltAngle = TILT_HOME;
  writeAngles();
}
void ServoControl::stop() {}
void ServoControl::update(int8_t panDirection, int8_t tiltDirection) {
  if (millis() - lastStepAt < SERVO_STEP_MS)
    return;
  lastStepAt = millis();
  panAngle = constrain(panAngle + panDirection, PAN_MIN, PAN_MAX);
  tiltAngle = constrain(tiltAngle + tiltDirection, TILT_MIN, TILT_MAX);
  writeAngles();
}
