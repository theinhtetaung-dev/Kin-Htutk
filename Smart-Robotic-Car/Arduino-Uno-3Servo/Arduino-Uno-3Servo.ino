#include "Config.h"
#include "Protocol.h"
#include "ServoControl.h"
#include <SoftwareSerial.h>
#include <Wire.h>

SoftwareSerial bluetooth(2, 3);
ServoControl mount;
volatile ControlPacket pendingPacket;
volatile bool packetReady = false;
volatile uint8_t rxFault = 0;
OperatingMode activeMode = MODE_IDLE;
bool armed = false, emergencyStopped = false, neutralRequired = true;
int8_t panDirection = 0, tiltDirection = 0;
unsigned long lastControllerAt = 0, lastBluetoothAt = 0;
char pairBuffer[3];
uint8_t pairLength = 0;

void receiveI2C(int count) {
  if (count != (int)sizeof(ControlPacket)) {
    while (Wire.available())
      Wire.read();
    rxFault = 1;
    return;
  }
  uint8_t *target = (uint8_t *)&pendingPacket;
  for (uint8_t i = 0; i < sizeof(ControlPacket); ++i)
    target[i] = Wire.read();
  packetReady = true;
}
void requestStatus() {
  StatusPacket status = {
      1, pendingPacket.sequence, (uint8_t)activeMode, armed, rxFault, 0};
  status.checksum = packetChecksum((uint8_t *)&status, sizeof(status) - 1);
  Wire.write((uint8_t *)&status, sizeof(status));
}
void stopMovement() {
  panDirection = tiltDirection = 0;
  mount.stop();
}
void applyPacket() {
  ControlPacket packet;
  noInterrupts();
  memcpy(&packet, (const void *)&pendingPacket, sizeof(packet));
  packetReady = false;
  interrupts();
  if (packet.version != 1 ||
      packet.checksum !=
          packetChecksum((uint8_t *)&packet, sizeof(packet) - 1)) {
    rxFault = 2;
    return;
  }
  lastControllerAt = millis();
  rxFault = 0;
  if (packet.type == MSG_ESTOP) {
    emergencyStopped = true;
    armed = false;
    stopMovement();
    return;
  }
  if (packet.mode > MODE_WEB)
    return;
  if (activeMode != packet.mode) {
    activeMode = (OperatingMode)packet.mode;
    armed = false;
    neutralRequired = true;
    stopMovement();
    mount.home();
  }
  if (emergencyStopped && packet.type == MSG_COMMAND && !packet.armed &&
      packet.primary == 0 && packet.secondary == 0)
    emergencyStopped = false;
  armed = packet.armed && !emergencyStopped;
  if (!armed) {
    stopMovement();
    return;
  }
  if (packet.type == MSG_COMMAND && activeMode != MODE_MANUAL) {
    if (packet.value == 1) {
      mount.home();
      stopMovement();
    } else {
      panDirection = constrain(packet.primary, -1, 1);
      tiltDirection = constrain(packet.secondary, -1, 1);
    }
  }
}
void processBluetooth() {
  while (bluetooth.available()) {
    char value = bluetooth.read();
    if (value == '\r')
      continue;
    if (value == '\n') {
      if (pairLength != 2 || !strchr("IDS", pairBuffer[0]) ||
          !strchr("Uds", pairBuffer[1])) {
        stopMovement();
        pairLength = 0;
        continue;
      }
      lastBluetoothAt = millis();
      int8_t pan = pairBuffer[0] == 'I' ? 1 : pairBuffer[0] == 'D' ? -1 : 0;
      int8_t tilt = pairBuffer[1] == 'U' ? 1 : pairBuffer[1] == 'd' ? -1 : 0;
      pairLength = 0;
      if (activeMode != MODE_MANUAL || !armed || emergencyStopped) {
        stopMovement();
        continue;
      }
      if (neutralRequired) {
        neutralRequired = pan != 0 || tilt != 0;
        stopMovement();
      } else {
        panDirection = pan;
        tiltDirection = tilt;
      }
    } else if (pairLength < 2)
      pairBuffer[pairLength++] = value;
    else {
      pairLength = 0;
      stopMovement();
    }
  }
}
void setup() {
  mount.begin();
  bluetooth.begin(9600);
  Wire.begin(I2C_ADDRESS);
  Wire.onReceive(receiveI2C);
  Wire.onRequest(requestStatus);
}
void loop() {
  if (packetReady)
    applyPacket();
  processBluetooth();
  if (millis() - lastControllerAt > CONTROLLER_TIMEOUT_MS ||
      (activeMode == MODE_MANUAL &&
       millis() - lastBluetoothAt > BLUETOOTH_TIMEOUT_MS)) {
    armed = false;
    neutralRequired = true;
    stopMovement();
  }
  if (armed) {
    if (activeMode == MODE_AUTO)
      mount.updateAuto();
    else
      mount.update(panDirection, tiltDirection);
  }
}
