#pragma once
#include <Wire.h>
#include "Protocol.h"
class I2CManager {
 public:
  void begin(); bool sendDrive(OperatingMode mode,bool armed,DriveCommand command,uint8_t speed); bool sendServo(OperatingMode mode,bool armed,int8_t pan,int8_t tilt,bool home=false); void emergencyStop(); void heartbeat(OperatingMode mode,bool armed); bool driverOnline()const{return driverOk;} bool servoOnline()const{return servoOk;}
 private:
  uint8_t sequence=0; bool driverOk=false,servoOk=false; bool send(uint8_t address,ControlPacket &packet); bool readStatus(uint8_t address,bool &state);
};

