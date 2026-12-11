#pragma once
#include "Protocol.h"
#include <Wire.h>
class I2CManager {
public:
  void begin();
  bool beginServo();
  void endServo();
  bool sendDrive(OperatingMode mode, bool armed, DriveCommand command,
                 uint8_t speed);
  bool sendServo(OperatingMode mode, bool armed, int8_t pan, int8_t tilt,
                 bool home = false);
  void emergencyStop();
  void heartbeat(OperatingMode mode, bool armed);
  bool driverOnline() const { return driverOk; }
  bool servoOnline() const { return servoOk; }
  bool servoActive() const { return servoBusActive; }

private:
  TwoWire driverBus = TwoWire(0);
  TwoWire servoBus = TwoWire(1);
  uint8_t sequence = 0;
  bool driverOk = false, servoOk = false;
  bool servoBusActive = false;
  bool send(TwoWire &bus, uint8_t address, ControlPacket &packet);
  bool readStatus(TwoWire &bus, uint8_t address, bool &state);
};
