#include "AutoDriving.h"
#include "CameraManager.h"
#include "CameraStream.h"
#include "Config.h"
#include "I2CManager.h"
#include "ModeManager.h"
#include "UltrasonicSensors.h"
#include "WebServerManager.h"
#include "WiFiConfig.h"
#include <Arduino.h>

ModeManager modes;
I2CManager i2c;
UltrasonicSensors distances;
AutoDriving automaticDriving;
CameraManager camera;
CameraStream stream;
WebServerManager web;
unsigned long lastHeartbeatAt = 0;
void startNetwork() {
  if (NETWORK_MODE == NETWORK_ACCESS_POINT) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);
    Serial.print(F("Access point IP: "));
    Serial.println(WiFi.softAPIP());
  } else {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);
    unsigned long started = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - started < 15000)
      delay(100);
    Serial.print(F("Station IP: "));
    Serial.println(WiFi.localIP());
  }
}
void setup() {
  Serial.begin(115200);
  modes.begin();
  i2c.begin();
  distances.begin();
  automaticDriving.begin();
  bool cameraReady = camera.begin();
  startNetwork();
  if (cameraReady)
    stream.begin(camera);
  web.begin(modes, i2c, distances, automaticDriving, cameraReady);
  i2c.emergencyStop();
  Serial.println(cameraReady ? F("CAMERA READY") : F("CAMERA ERROR"));
}
void loop() {
  distances.update();
  web.enforceTimeout();
  if (modes.mode() == MODE_AUTO) {
    automaticDriving.setEnabled(modes.isArmed());
    automaticDriving.update(distances, i2c, modes.isArmed());
  }
  if (millis() - lastHeartbeatAt >= HEARTBEAT_INTERVAL_MS) {
    lastHeartbeatAt = millis();
    i2c.heartbeat(modes.mode(), modes.isArmed());
  }
  delay(1);
}
