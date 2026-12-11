#include "ModeManager.h"
void ModeManager::begin() {
  currentMode = MODE_IDLE;
  armed = false;
  estop = false;
}
bool ModeManager::changeMode(OperatingMode next) {
  if (next > MODE_WEB || estop)
    return false;
  armed = false;
  currentMode = next;
  return true;
}
void ModeManager::arm() {
  if (!estop && currentMode != MODE_IDLE)
    armed = true;
}
void ModeManager::disarm() { armed = false; }
void ModeManager::emergencyStop() {
  estop = true;
  armed = false;
  currentMode = MODE_IDLE;
}
bool ModeManager::clearEmergencyStop() {
  estop = false;
  armed = false;
  currentMode = MODE_IDLE;
  return true;
}
