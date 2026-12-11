#pragma once
#include "Protocol.h"
class ModeManager {
public:
  void begin();
  bool changeMode(OperatingMode next);
  void arm();
  void disarm();
  void emergencyStop();
  bool clearEmergencyStop();
  OperatingMode mode() const { return currentMode; }
  bool isArmed() const { return armed; }
  bool isEmergencyStopped() const { return estop; }

private:
  OperatingMode currentMode = MODE_IDLE;
  bool armed = false, estop = false;
};
