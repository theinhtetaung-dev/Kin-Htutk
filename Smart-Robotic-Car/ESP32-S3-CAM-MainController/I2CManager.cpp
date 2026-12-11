#include "I2CManager.h"
#include "Config.h"
void I2CManager::begin() {
  driverBus.begin(UNO_DRIVER_I2C_SDA, UNO_DRIVER_I2C_SCL, I2C_CLOCK_HZ);
  servoBus.begin(UNO_SERVO_I2C_SDA, UNO_SERVO_I2C_SCL, I2C_CLOCK_HZ);
  driverBus.setTimeOut(100);
  servoBus.setTimeOut(100);
}
bool I2CManager::send(TwoWire &bus, uint8_t address, ControlPacket &packet) {
  packet.version = 1;
  packet.sequence = ++sequence;
  packet.checksum = packetChecksum((uint8_t *)&packet, sizeof(packet) - 1);
  bus.beginTransmission(address);
  bus.write((uint8_t *)&packet, sizeof(packet));
  return bus.endTransmission() == 0;
}
bool I2CManager::sendDrive(OperatingMode mode, bool armed, DriveCommand command,
                           uint8_t speed) {
  ControlPacket p = {
      1, MSG_COMMAND, 0, (uint8_t)mode, (uint8_t)armed, (int8_t)command,
      0, speed,       0};
  return driverOk = send(driverBus, UNO_DRIVER_ADDRESS, p);
}
bool I2CManager::sendServo(OperatingMode mode, bool armed, int8_t pan,
                           int8_t tilt, bool home) {
  ControlPacket p = {1,
                     MSG_COMMAND,
                     0,
                     (uint8_t)mode,
                     (uint8_t)armed,
                     pan,
                     tilt,
                     (uint8_t)(home ? 1 : 0),
                     0};
  return servoOk = send(servoBus, UNO_SERVO_ADDRESS, p);
}
void I2CManager::emergencyStop() {
  ControlPacket p = {1, MSG_ESTOP, 0, MODE_IDLE, 0, 0, 0, 0, 0};
  driverOk = send(driverBus, UNO_DRIVER_ADDRESS, p);
  servoOk = send(servoBus, UNO_SERVO_ADDRESS, p);
}
bool I2CManager::readStatus(TwoWire &bus, uint8_t address, bool &state) {
  uint8_t count = bus.requestFrom(address, (uint8_t)sizeof(StatusPacket));
  if (count != sizeof(StatusPacket)) {
    while (bus.available())
      bus.read();
    return state = false;
  }
  StatusPacket p;
  uint8_t *b = (uint8_t *)&p;
  for (uint8_t i = 0; i < sizeof(p); ++i)
    b[i] = bus.read();
  return state =
             p.version == 1 && p.checksum == packetChecksum(b, sizeof(p) - 1);
}
void I2CManager::heartbeat(OperatingMode mode, bool armed) {
  ControlPacket p = {
      1, MSG_HEARTBEAT, 0, (uint8_t)mode, (uint8_t)armed, 0, 0, 0, 0};
  driverOk = send(driverBus, UNO_DRIVER_ADDRESS, p);
  servoOk = send(servoBus, UNO_SERVO_ADDRESS, p);
  readStatus(driverBus, UNO_DRIVER_ADDRESS, driverOk);
  readStatus(servoBus, UNO_SERVO_ADDRESS, servoOk);
}
