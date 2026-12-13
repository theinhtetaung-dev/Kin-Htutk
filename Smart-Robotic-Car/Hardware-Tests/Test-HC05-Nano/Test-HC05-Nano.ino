#include <SoftwareSerial.h>

constexpr uint8_t BT_RX_PIN = 2;
constexpr uint8_t BT_TX_PIN = 3;
constexpr unsigned long BT_BAUD = 9600;
constexpr unsigned long SEND_INTERVAL_MS = 1000;

SoftwareSerial bluetooth(BT_RX_PIN, BT_TX_PIN);

const char *const testMessages[] = {"S0", "F100", "S0", "B120", "S0",
                                    "L140", "S0", "R160"};
constexpr uint8_t MESSAGE_COUNT =
    sizeof(testMessages) / sizeof(testMessages[0]);

unsigned long lastSendAt = 0;
uint8_t messageIndex = 0;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(BT_BAUD);
  Serial.println(F("HC-05 Nano transmitter test ready"));
  Serial.println(F("Nano pins: RX=D2, TX=D3"));
}

void loop() {
  while (bluetooth.available())
    Serial.write(bluetooth.read());

  if (millis() - lastSendAt < SEND_INTERVAL_MS)
    return;

  lastSendAt = millis();
  const char *message = testMessages[messageIndex];
  bluetooth.println(message);
  Serial.print(F("SENT: "));
  Serial.println(message);
  messageIndex = (messageIndex + 1) % MESSAGE_COUNT;
}
