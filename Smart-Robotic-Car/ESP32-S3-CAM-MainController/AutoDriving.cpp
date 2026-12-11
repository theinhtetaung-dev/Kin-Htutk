#include "AutoDriving.h"
#include "Config.h"
void AutoDriving::begin() {
  enabled = false;
  state = STOPPED;
}
void AutoDriving::setEnabled(bool value) {
  enabled = value;
  if (!value)
    state = STOPPED;
}
void AutoDriving::update(UltrasonicSensors &s, I2CManager &bus, bool armed) {
  auto front = s.front();
  auto rear = s.rear();
  bool fresh =
      millis() - front.measuredAt < 500 && millis() - rear.measuredAt < 500;
  if (!enabled || !armed || !fresh || !front.valid || !rear.valid) {
    bus.sendDrive(MODE_AUTO, armed, DRIVE_STOP, 0);
    state = STOPPED;
    return;
  }
  if (front.centimeters >= CLEAR_DISTANCE_CM) {
    bus.sendDrive(MODE_AUTO, true, DRIVE_FORWARD, AUTO_SPEED);
    state = FORWARD;
  } else if (front.centimeters < OBSTACLE_DISTANCE_CM) {
    if (state != TURNING) {
      state = TURNING;
      stateSince = millis();
    }
    if (millis() - stateSince < 600)
      bus.sendDrive(MODE_AUTO, true, DRIVE_LEFT, AUTO_SPEED);
    else {
      state = STOPPED;
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
    }
  } else
    bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
}
