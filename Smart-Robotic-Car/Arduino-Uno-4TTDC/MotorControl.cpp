#include "MotorControl.h"
#include "Config.h"
MotorControl::MotorControl()
    : motors{AF_DCMotor(1), AF_DCMotor(2), AF_DCMotor(3), AF_DCMotor(4)} {}
void MotorControl::begin() { stop(); }
void MotorControl::stop() {
  for (uint8_t i = 0; i < 4; ++i)
    motors[i].run(RELEASE);
}
void MotorControl::runMotor(uint8_t index, int8_t direction,
                            uint8_t speedValue) {
  const bool inverted[] = {MOTOR_1_INVERTED, MOTOR_2_INVERTED, MOTOR_3_INVERTED,
                           MOTOR_4_INVERTED};
  if (inverted[index])
    direction = -direction;
  motors[index].setSpeed(speedValue);
  motors[index].run(direction > 0   ? FORWARD
                    : direction < 0 ? BACKWARD
                                    : RELEASE);
}
void MotorControl::drive(DriveCommand command, uint8_t speedValue) {
  int8_t left = 0, right = 0;
  if (command == DRIVE_FORWARD)
    left = right = -1;
  else if (command == DRIVE_BACKWARD)
    left = right = 1;
  else if (command == DRIVE_LEFT) {
    left = -1;
    right = 1;
  } else if (command == DRIVE_RIGHT) {
    left = 1;
    right = -1;
  }
  runMotor(0, left, speedValue);
  runMotor(2, left, speedValue);
  runMotor(1, right, speedValue);
  runMotor(3, right, speedValue);
}
