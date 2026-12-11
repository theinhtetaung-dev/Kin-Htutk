#pragma once
#include <Arduino.h>
enum OperatingMode : uint8_t {
  MODE_IDLE = 0,
  MODE_MANUAL = 1,
  MODE_AUTO = 2,
  MODE_WEB = 3
};
enum MessageType : uint8_t {
  MSG_COMMAND = 1,
  MSG_HEARTBEAT = 2,
  MSG_ESTOP = 3,
  MSG_STATUS = 4
};
struct __attribute__((packed)) ControlPacket {
  uint8_t version, type, sequence, mode, armed;
  int8_t primary, secondary;
  uint8_t value, checksum;
};
struct __attribute__((packed)) StatusPacket {
  uint8_t version, sequence, mode, armed, fault, checksum;
};
inline uint8_t packetChecksum(const uint8_t *bytes, size_t length) {
  uint8_t value = 0;
  while (length--)
    value ^= *bytes++;
  return value;
}
