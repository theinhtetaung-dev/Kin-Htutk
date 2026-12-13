#include <SoftwareSerial.h>

constexpr uint8_t BT_RX_PIN = A0;
constexpr uint8_t BT_TX_PIN = A1;
constexpr unsigned long BT_BAUD = 9600;

SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);

char receiveBuffer[16];
uint8_t receiveLength = 0;

void handleMessage() {
  receiveBuffer[receiveLength] = 0;
  Serial.print(F("RECEIVED: "));
  Serial.println(receiveBuffer);

  bluetooth.print(F("ACK: "));
  bluetooth.println(receiveBuffer);
  receiveLength = 0;
}

void setup() {
  Serial.begin(9600);
  bluetooth.begin(BT_BAUD);
  Serial.println(F("HC-05 Uno receiver test ready"));
  Serial.println(F("Uno pins: RX=A0, TX=A1"));
}

void loop() {
  while (bluetooth.available()) {
    const char value = bluetooth.read();
    if (value == '\r')
      continue;
    if (value == '\n') {
      if (receiveLength > 0)
        handleMessage();
      continue;
    }
    if (receiveLength < sizeof(receiveBuffer) - 1) {
      receiveBuffer[receiveLength++] = value;
    } else {
      receiveLength = 0;
      Serial.println(F("ERROR: received message is too long"));
    }
  }
}
