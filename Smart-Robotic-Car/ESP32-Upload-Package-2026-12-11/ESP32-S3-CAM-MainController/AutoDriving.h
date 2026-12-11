#pragma once
#include "I2CManager.h"
#include "UltrasonicSensors.h"
class AutoDriving {
public:
  void begin();
  void setEnabled(bool value);
  bool isEnabled() const { return enabled; }
  void update(UltrasonicSensors &sensors, I2CManager &bus, bool armed);

private:
  bool enabled = false;
  enum State {
    STOPPED,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT
  } state = STOPPED;
  uint8_t currentSpeed = 0;
  unsigned long stateSince = 0;
  unsigned long stateDurationMs = 0;
  unsigned long lastCommandAt = 0;

  void enterState(State nextState);
  void beginRandomForward();
  void beginRandomTurn();
  uint8_t safeSpeed(float distance) const;
  uint8_t accelerateToward(uint8_t targetSpeed);
};
