#pragma once
#include "Protocol.h"
#include <AFMotor.h>
class MotorControl {
public:
  MotorControl();
  void begin();
  void drive(DriveCommand command, uint8_t speedValue);
  void stop();

private:
  AF_DCMotor motors[4];
  void runMotor(uint8_t index, int8_t direction, uint8_t speedValue);
};
