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
  enum State { STOPPED, FORWARD, TURNING } state = STOPPED;
  unsigned long stateSince = 0;
};
