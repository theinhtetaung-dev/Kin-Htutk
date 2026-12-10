#include "I2CManager.h"
#include "Config.h"
void I2CManager::begin(){Wire.begin(ARDUINO_I2C_SDA,ARDUINO_I2C_SCL,I2C_CLOCK_HZ);}
bool I2CManager::send(uint8_t address,ControlPacket &packet){packet.version=1;packet.sequence=++sequence;packet.checksum=packetChecksum((uint8_t*)&packet,sizeof(packet)-1);Wire.beginTransmission(address);Wire.write((uint8_t*)&packet,sizeof(packet));return Wire.endTransmission()==0;}
bool I2CManager::sendDrive(OperatingMode mode,bool armed,DriveCommand command,uint8_t speed){ControlPacket p={1,MSG_COMMAND,0,(uint8_t)mode,(uint8_t)armed,(int8_t)command,0,speed,0};return driverOk=send(UNO_DRIVER_ADDRESS,p);}
bool I2CManager::sendServo(OperatingMode mode,bool armed,int8_t pan,int8_t tilt,bool home){ControlPacket p={1,MSG_COMMAND,0,(uint8_t)mode,(uint8_t)armed,pan,tilt,(uint8_t)(home?1:0),0};return servoOk=send(UNO_SERVO_ADDRESS,p);}
void I2CManager::emergencyStop(){ControlPacket p={1,MSG_ESTOP,0,MODE_IDLE,0,0,0,0,0};driverOk=send(UNO_DRIVER_ADDRESS,p);servoOk=send(UNO_SERVO_ADDRESS,p);}
bool I2CManager::readStatus(uint8_t address,bool &state){uint8_t count=Wire.requestFrom(address,(uint8_t)sizeof(StatusPacket));if(count!=sizeof(StatusPacket)){while(Wire.available())Wire.read();return state=false;}StatusPacket p;uint8_t* b=(uint8_t*)&p;for(uint8_t i=0;i<sizeof(p);++i)b[i]=Wire.read();return state=p.version==1&&p.checksum==packetChecksum(b,sizeof(p)-1);}
void I2CManager::heartbeat(OperatingMode mode,bool armed){ControlPacket p={1,MSG_HEARTBEAT,0,(uint8_t)mode,(uint8_t)armed,0,0,0,0};driverOk=send(UNO_DRIVER_ADDRESS,p);servoOk=send(UNO_SERVO_ADDRESS,p);readStatus(UNO_DRIVER_ADDRESS,driverOk);readStatus(UNO_SERVO_ADDRESS,servoOk);}

