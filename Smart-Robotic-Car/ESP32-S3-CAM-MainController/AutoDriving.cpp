#include "AutoDriving.h"
#include "Config.h"

void AutoDriving::begin() {
  enabled = false;
  state = STOPPED;
  currentSpeed = 0;
  stateSince = millis();
  lastCommandAt = 0;
}

void AutoDriving::setEnabled(bool value) {
  if (enabled == value)
    return;
  enabled = value;
  currentSpeed = 0;
  stateSince = millis();
  state = STOPPED;
}

void AutoDriving::enterState(State nextState) {
  state = nextState;
  stateSince = millis();
  currentSpeed = 0;
}

void AutoDriving::beginNextTurn() {
  enterState(nextTurnLeft ? TURNING_LEFT : TURNING_RIGHT);
  nextTurnLeft = !nextTurnLeft;
}

uint8_t AutoDriving::safeSpeed(float distance) const {
  if (distance <= AUTO_STOP_DISTANCE_CM)
    return 0;
  if (distance >= AUTO_SLOWDOWN_DISTANCE_CM)
    return AUTO_CRUISE_SPEED;
  float range = AUTO_SLOWDOWN_DISTANCE_CM - AUTO_STOP_DISTANCE_CM;
  float position = distance - AUTO_STOP_DISTANCE_CM;
  return (uint8_t)(AUTO_CRUISE_SPEED * position / range);
}

uint8_t AutoDriving::accelerateToward(uint8_t targetSpeed) {
  // Follow a safer lower speed immediately, but ramp acceleration smoothly.
  if (targetSpeed <= currentSpeed)
    return currentSpeed = targetSpeed;
  uint16_t increased = currentSpeed + AUTO_ACCELERATION_STEP;
  currentSpeed = increased < targetSpeed ? increased : targetSpeed;
  return currentSpeed;
}

void AutoDriving::update(UltrasonicSensors &s, I2CManager &bus, bool armed) {
  unsigned long now = millis();
  if (now - lastCommandAt < AUTO_COMMAND_INTERVAL_MS)
    return;
  lastCommandAt = now;

  auto front = s.front();
  auto rear = s.rear();
  bool fresh = now - front.measuredAt < 500 && now - rear.measuredAt < 500;
  if (!enabled || !armed || !fresh || !front.valid || !rear.valid) {
    bus.sendDrive(MODE_AUTO, armed, DRIVE_STOP, 0);
    state = STOPPED;
    currentSpeed = 0;
    return;
  }

  if (state == STOPPED) {
    enterState(MOVING_FORWARD);
    bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
    return;
  }

  if (state == MOVING_FORWARD) {
    uint8_t targetSpeed = safeSpeed(front.centimeters);
    if (targetSpeed == 0) {
      enterState(MOVING_BACKWARD);
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
      return;
    }
    bus.sendDrive(MODE_AUTO, true, DRIVE_FORWARD,
                  accelerateToward(targetSpeed));
    return;
  }

  if (state == MOVING_BACKWARD) {
    unsigned long elapsed = now - stateSince;
    if (elapsed < AUTO_DIRECTION_PAUSE_MS) {
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
      return;
    }
    if (rear.centimeters <= AUTO_STOP_DISTANCE_CM ||
        elapsed >= AUTO_DIRECTION_PAUSE_MS + AUTO_REVERSE_DURATION_MS) {
      beginNextTurn();
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
      return;
    }
    bus.sendDrive(MODE_AUTO, true, DRIVE_BACKWARD,
                  accelerateToward(safeSpeed(rear.centimeters)));
    return;
  }

  if (state == TURNING_LEFT || state == TURNING_RIGHT) {
    unsigned long elapsed = now - stateSince;
    if (elapsed < AUTO_DIRECTION_PAUSE_MS) {
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
      return;
    }
    if (elapsed >= AUTO_DIRECTION_PAUSE_MS + AUTO_FULL_TURN_DURATION_MS) {
      enterState(MOVING_FORWARD);
      bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
      return;
    }
    DriveCommand command =
        state == TURNING_LEFT ? DRIVE_LEFT : DRIVE_RIGHT;
    bus.sendDrive(MODE_AUTO, true, command,
                  accelerateToward(AUTO_TURN_SPEED));
    return;
  }

  bus.sendDrive(MODE_AUTO, true, DRIVE_STOP, 0);
}
