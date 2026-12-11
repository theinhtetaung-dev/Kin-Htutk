#include <Arduino.h>
#include "ServoControl.h"
#include "Config.h"
void ServoControl::begin() {
  servos[0].attach(SERVO_1_PIN, SERVO_MIN_US, SERVO_MAX_US);
  servos[1].attach(SERVO_2_PIN, SERVO_MIN_US, SERVO_MAX_US);
  servos[2].attach(SERVO_3_PIN, SERVO_MIN_US, SERVO_MAX_US);
  home();
  randomSeed(analogRead(A0));
  lastStepAt = millis();
  nextTargetAt = millis() + AUTO_TARGET_MIN_MS;
}
int ServoControl::pulseFor(int angle, bool inverted) {
  angle = constrain(angle, 0, 180);
  if (inverted)
    angle = 180 - angle;
  return map(angle, 0, 180, SERVO_MIN_US, SERVO_MAX_US);
}
void ServoControl::writeAngles() {
  int servo1Angle = constrain(panAngle, SERVO_1_MIN, SERVO_1_MAX);
  int servo2Angle = constrain(panAngle - SERVO_1_MAX, SERVO_2_MIN, SERVO_2_MAX);
  servos[0].writeMicroseconds(pulseFor(servo1Angle, SERVO_1_INVERTED));
  servos[1].writeMicroseconds(pulseFor(servo2Angle, SERVO_2_INVERTED));
  servos[2].writeMicroseconds(pulseFor(tiltAngle, SERVO_3_INVERTED));
}
void ServoControl::home() {
  panAngle = PAN_HOME;
  tiltAngle = TILT_HOME;
  targetPanAngle = PAN_HOME;
  targetTiltAngle = TILT_HOME;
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
void ServoControl::chooseAutoTarget() {
  targetPanAngle = constrain(
      panAngle + random(-AUTO_PAN_CHANGE, AUTO_PAN_CHANGE + 1), PAN_MIN,
      PAN_MAX);
  targetTiltAngle = constrain(
      tiltAngle + random(-AUTO_TILT_CHANGE, AUTO_TILT_CHANGE + 1), TILT_MIN,
      TILT_MAX);
  nextTargetAt = millis() + random(AUTO_TARGET_MIN_MS, AUTO_TARGET_MAX_MS + 1);
}
void ServoControl::updateAuto() {
  unsigned long now = millis();
  if (now >= nextTargetAt && panAngle == targetPanAngle &&
      tiltAngle == targetTiltAngle)
    chooseAutoTarget();
  if (now - lastStepAt < SERVO_STEP_MS)
    return;
  lastStepAt = now;
  if (panAngle < targetPanAngle)
    panAngle++;
  else if (panAngle > targetPanAngle)
    panAngle--;
  if (tiltAngle < targetTiltAngle)
    tiltAngle++;
  else if (tiltAngle > targetTiltAngle)
    tiltAngle--;
  writeAngles();
}
