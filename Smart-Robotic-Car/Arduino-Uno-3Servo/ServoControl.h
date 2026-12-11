#pragma once
#include <Servo.h>
class ServoControl {
public:
  void begin();
  void update(int8_t panDirection, int8_t tiltDirection);
  void stop();
  void home();
  int pan() const { return panAngle; }
  int tilt() const { return tiltAngle; }

private:
  Servo servos[3];
  int panAngle, tiltAngle;
  unsigned long lastStepAt;
  void writeAngles();
  int pulseFor(int angle, bool inverted);
};
