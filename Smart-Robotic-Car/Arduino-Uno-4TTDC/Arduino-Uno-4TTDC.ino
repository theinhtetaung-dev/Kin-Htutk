#include "Config.h"
#include "MotorControl.h"
#include "Protocol.h"
#include <SoftwareSerial.h>
#include <Wire.h>

SoftwareSerial bluetooth(A0, A1);
MotorControl motors;
volatile ControlPacket pendingPacket;
volatile bool packetReady = false;
volatile uint8_t rxFault = 0;
OperatingMode activeMode = MODE_IDLE;
bool armed = false, emergencyStopped = false, neutralRequired = true;
unsigned long lastControllerAt = 0, lastBluetoothAt = 0;
char bluetoothBuffer[8];
uint8_t bluetoothLength = 0;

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
    motors.stop();
    return;
  }
  if (packet.mode > MODE_WEB)
    return;
  if (activeMode != packet.mode) {
    motors.stop();
    activeMode = (OperatingMode)packet.mode;
    armed = false;
    neutralRequired = true;
  }
  if (emergencyStopped && packet.type == MSG_COMMAND && !packet.armed &&
      packet.primary == DRIVE_STOP)
    emergencyStopped = false;
  armed = packet.armed && !emergencyStopped;
  if (!armed)
    motors.stop();
  if (packet.type == MSG_COMMAND && activeMode != MODE_MANUAL) {
    if (neutralRequired) {
      neutralRequired = packet.primary != DRIVE_STOP;
      motors.stop();
    } else
      motors.drive((DriveCommand)packet.primary, packet.value);
  }
}
void processBluetooth() {
  while (bluetooth.available()) {
    char value = bluetooth.read();
    if (value == '\r')
      continue;
    if (value == '\n') {
      bluetoothBuffer[bluetoothLength] = 0;
      char command = bluetoothBuffer[0];
      long speedValue = strtol(bluetoothBuffer + 1, nullptr, 10);
      bool valid = bluetoothLength >= 2 && strchr("FBLRS", command) &&
                   speedValue >= 0 && speedValue <= 255;
      bluetoothLength = 0;
      if (!valid || activeMode != MODE_MANUAL || !armed || emergencyStopped) {
        motors.stop();
        return;
      }
      lastBluetoothAt = millis();
      DriveCommand drive = command == 'F'   ? DRIVE_FORWARD
                           : command == 'B' ? DRIVE_BACKWARD
                           : command == 'L' ? DRIVE_LEFT
                           : command == 'R' ? DRIVE_RIGHT
                                            : DRIVE_STOP;
      if (neutralRequired) {
        neutralRequired = drive != DRIVE_STOP;
        motors.stop();
      } else
        motors.drive(drive, (uint8_t)speedValue);
    } else if (bluetoothLength < sizeof(bluetoothBuffer) - 1 &&
               ((value >= '0' && value <= '9') ||
                (bluetoothLength == 0 && strchr("FBLRS", value))))
      bluetoothBuffer[bluetoothLength++] = value;
    else {
      bluetoothLength = 0;
      motors.stop();
    }
  }
}
void setup() {
  motors.begin();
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
    motors.stop();
    armed = false;
    neutralRequired = true;
  }
}
