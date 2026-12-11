#pragma once
#include <Servo.h>
class ServoControl {
public:
  void begin();
  void update(int8_t panDirection, int8_t tiltDirection);
  void updateAuto();
  void stop();
  void home();
  int pan() const { return panAngle; }
  int tilt() const { return tiltAngle; }

private:
  Servo servos[3];
  int panAngle, tiltAngle;
  int targetPanAngle, targetTiltAngle;
  unsigned long lastStepAt;
  unsigned long nextTargetAt;
  void writeAngles();
  void chooseAutoTarget();
  int pulseFor(int angle, bool inverted);
};
