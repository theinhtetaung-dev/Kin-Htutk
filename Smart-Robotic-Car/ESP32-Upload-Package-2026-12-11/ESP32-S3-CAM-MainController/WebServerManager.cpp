#include "WebServerManager.h"
#include "Config.h"
#include "WebAssets.h"
#include <Arduino.h>
ModeManager *WebServerManager::mode;
I2CManager *WebServerManager::bus;
UltrasonicSensors *WebServerManager::sensors;
AutoDriving *WebServerManager::automatic;
CameraManager *WebServerManager::camera;
bool WebServerManager::cameraOk = false;
bool WebServerManager::automaticServoActive = false;
SemaphoreHandle_t WebServerManager::peripheralMutex = nullptr;
unsigned long WebServerManager::lastControlAt = 0;
unsigned long WebServerManager::lastAutomaticServoAttemptAt = 0;
bool WebServerManager::begin(ModeManager &m, I2CManager &b,
                             UltrasonicSensors &s, AutoDriving &a, CameraManager &cam) {
  mode = &m;
  bus = &b;
  sensors = &s;
  automatic = &a;
  camera = &cam;
  cameraOk = cam.ready();
  if (!peripheralMutex)
    peripheralMutex = xSemaphoreCreateMutex();
  httpd_config_t c = HTTPD_DEFAULT_CONFIG();
  c.max_uri_handlers = 8;
  if (httpd_start(&server, &c) != ESP_OK)
    return false;
  httpd_uri_t u = {};
  u.uri = "/";
  u.method = HTTP_GET;
  u.handler = root;
  httpd_register_uri_handler(server, &u);
  u.uri = "/manifest.webmanifest";
  u.handler = manifest;
  httpd_register_uri_handler(server, &u);
  u.uri = "/sw.js";
  u.handler = serviceWorker;
  httpd_register_uri_handler(server, &u);
  u.uri = "/app-icon.svg";
  u.handler = appIcon;
  httpd_register_uri_handler(server, &u);
  u.uri = "/api/command";
  u.method = HTTP_POST;
  u.handler = command;
  httpd_register_uri_handler(server, &u);
  u.uri = "/api/status";
  u.method = HTTP_GET;
  u.handler = status;
  httpd_register_uri_handler(server, &u);
  u.uri = "/api/stop";
  u.method = HTTP_POST;
  u.handler = stop;
  return httpd_register_uri_handler(server, &u) == ESP_OK;
}
esp_err_t WebServerManager::root(httpd_req_t *r) {
  httpd_resp_set_type(r, "text/html");
  httpd_resp_set_hdr(r, "Cache-Control", "no-cache");
  return httpd_resp_send(r, INDEX_HTML, HTTPD_RESP_USE_STRLEN);
}
esp_err_t WebServerManager::manifest(httpd_req_t *r) {
  httpd_resp_set_type(r, "application/manifest+json");
  httpd_resp_set_hdr(r, "Cache-Control", "public, max-age=3600");
  return httpd_resp_send(r, WEB_MANIFEST, HTTPD_RESP_USE_STRLEN);
}
esp_err_t WebServerManager::serviceWorker(httpd_req_t *r) {
  httpd_resp_set_type(r, "application/javascript");
  httpd_resp_set_hdr(r, "Cache-Control", "no-cache");
  httpd_resp_set_hdr(r, "Service-Worker-Allowed", "/");
  return httpd_resp_send(r, SERVICE_WORKER, HTTPD_RESP_USE_STRLEN);
}
esp_err_t WebServerManager::appIcon(httpd_req_t *r) {
  httpd_resp_set_type(r, "image/svg+xml");
  httpd_resp_set_hdr(r, "Cache-Control", "public, max-age=86400");
  return httpd_resp_send(r, APP_ICON, HTTPD_RESP_USE_STRLEN);
}
static bool has(const char *b, const char *v) {
  return strstr(b, v) != nullptr;
}
static int jsonNumber(const char *b, const char *key, int fallback) {
  const char *p = strstr(b, key);
  if (!p)
    return fallback;
  p = strchr(p, ':');
  return p ? atoi(p + 1) : fallback;
}
bool WebServerManager::setCameraActive(bool enabled) {
  if (!peripheralMutex ||
      xSemaphoreTake(peripheralMutex, pdMS_TO_TICKS(2000)) != pdTRUE)
    return false;
  bool result = true;
  if (enabled) {
    bus->endServo();
    delay(20);
    cameraOk = camera->begin();
    result = cameraOk;
  } else {
    result = camera->end();
    cameraOk = camera->ready();
  }
  xSemaphoreGive(peripheralMutex);
  return result;
}
bool WebServerManager::setServoActive(bool enabled) {
  if (!peripheralMutex ||
      xSemaphoreTake(peripheralMutex, pdMS_TO_TICKS(2000)) != pdTRUE)
    return false;
  bool result = true;
  if (enabled) {
    if (!camera->end()) {
      result = false;
    } else {
      cameraOk = false;
      delay(20);
      result = bus->beginServo();
    }
  } else {
    bus->endServo();
  }
  xSemaphoreGive(peripheralMutex);
  return result;
}
void WebServerManager::updateAutomaticMode(bool active) {
  if (active) {
    if (automaticServoActive && bus->servoActive())
      return;
    unsigned long now = millis();
    if (now - lastAutomaticServoAttemptAt < 1000)
      return;
    lastAutomaticServoAttemptAt = now;
    automaticServoActive = setServoActive(true);
    return;
  }
  if (automaticServoActive) {
    setServoActive(false);
    automaticServoActive = false;
  }
}
esp_err_t WebServerManager::command(httpd_req_t *r) {
  char body[192] = {};
  int length = min((int)r->content_len, (int)sizeof(body) - 1);
  if (httpd_req_recv(r, body, length) <= 0)
    return httpd_resp_send_err(r, HTTPD_400_BAD_REQUEST, "Invalid body");
  lastControlAt = millis();
  if (has(body, "\"action\":\"camera-power\"")) {
    bool enabled = has(body, "\"enabled\":true");
    if (!setCameraActive(enabled)) {
      httpd_resp_set_status(r, "503 Service Unavailable");
      httpd_resp_set_type(r, "text/plain");
      return httpd_resp_sendstr(r, "Camera state change failed");
    }
  } else if (has(body, "\"action\":\"servo-power\"")) {
    bool enabled = has(body, "\"enabled\":true");
    if (!setServoActive(enabled)) {
      httpd_resp_set_status(r, "503 Service Unavailable");
      httpd_resp_set_type(r, "text/plain");
      return httpd_resp_sendstr(r, "Servo I2C state change failed");
    }
  } else if (has(body, "\"action\":\"estop\"")) {
    mode->emergencyStop();
    automatic->setEnabled(false);
    bus->emergencyStop();
  } else if (has(body, "\"action\":\"reset-estop\"")) {
    mode->clearEmergencyStop();
    bus->sendDrive(MODE_IDLE, false, DRIVE_STOP, 0);
    bus->sendServo(MODE_IDLE, false, 0, 0);
  } else if (has(body, "\"action\":\"disarm\"")) {
    mode->disarm();
    automatic->setEnabled(false);
    bus->sendDrive(mode->mode(), false, DRIVE_STOP, 0);
    bus->sendServo(mode->mode(), false, 0, 0);
  } else if (has(body, "\"action\":\"arm\"")) {
    mode->arm();
  } else if (has(body, "\"action\":\"mode\"")) {
    int value = jsonNumber(body, "\"value\"", 0);
    bus->sendDrive(MODE_IDLE, false, DRIVE_STOP, 0);
    bus->sendServo(MODE_IDLE, false, 0, 0);
    automatic->setEnabled(false);
    if (!mode->changeMode((OperatingMode)value)) {
      httpd_resp_set_status(r, "409 Conflict");
      httpd_resp_set_type(r, "text/plain");
      return httpd_resp_sendstr(r, "Mode rejected");
    }
    bus->heartbeat(mode->mode(), false);
    if (!bus->driverOnline()) {
      mode->changeMode(MODE_IDLE);
      bus->heartbeat(MODE_IDLE, false);
      httpd_resp_set_status(r, "503 Service Unavailable");
      httpd_resp_set_type(r, "text/plain");
      return httpd_resp_sendstr(r, "Controller acknowledgement failed");
    }
  } else if (has(body, "\"action\":\"drive\"")) {
    char *c = strstr(body, "\"command\"");
    c = c ? strchr(c, ':') : nullptr;
    c = c ? strchr(c, '\"') : nullptr;
    char value = c ? c[1] : 'S';
    DriveCommand d = value == 'F'   ? DRIVE_FORWARD
                     : value == 'B' ? DRIVE_BACKWARD
                     : value == 'L' ? DRIVE_LEFT
                     : value == 'R' ? DRIVE_RIGHT
                                    : DRIVE_STOP;
    if (mode->mode() != MODE_WEB || !mode->isArmed())
      d = DRIVE_STOP;
    bus->sendDrive(mode->mode(), mode->isArmed(), d,
                   constrain(jsonNumber(body, "\"speed\"", 0), 0, 255));
  } else if (has(body, "\"action\":\"servo\"")) {
    char *c = strstr(body, "\"command\"");
    c = c ? strchr(c, ':') : nullptr;
    c = c ? strchr(c, '\"') : nullptr;
    char value = c ? c[1] : 'S';
    int8_t pan = value == 'L'   ? -1
                 : value == 'R' ? 1
                                : 0,
           tilt = value == 'U'   ? 1
                  : value == 'D' ? -1
                                 : 0;
    if (mode->mode() != MODE_WEB || !mode->isArmed())
      pan = tilt = 0;
    bus->sendServo(mode->mode(), mode->isArmed(), pan, tilt);
  } else if (has(body, "\"action\":\"home\"")) {
    bus->sendServo(mode->mode(), mode->isArmed(), 0, 0, true);
  } else if (has(body, "\"action\":\"camera-resolution\"")) {
    framesize_t frameSize = has(body, "\"resolution\":\"xga\"") ? FRAMESIZE_XGA
                           : has(body, "\"resolution\":\"svga\"") ? FRAMESIZE_SVGA
                           : has(body, "\"resolution\":\"vga\"") ? FRAMESIZE_VGA
                           : FRAMESIZE_QVGA;
    if (!cameraOk || !camera->setResolution(frameSize)) {
      httpd_resp_set_status(r, "503 Service Unavailable");
      httpd_resp_set_type(r, "text/plain");
      return httpd_resp_sendstr(r, "Camera resolution change failed");
    }
  } else if (!has(body, "\"action\":\"heartbeat\""))
    return httpd_resp_send_err(r, HTTPD_400_BAD_REQUEST, "Unknown action");
  httpd_resp_set_type(r, "application/json");
  return httpd_resp_sendstr(r, "{\"ok\":true}");
}
esp_err_t WebServerManager::status(httpd_req_t *r) {
  char json[320];
  auto f = sensors->front(), b = sensors->rear();
  snprintf(json, sizeof(json),
           "{\"mode\":%u,\"armed\":%s,\"estop\":%s,\"driver\":%s,\"servo\":%s,"
           "\"camera\":%s,\"cameraActive\":%s,\"servoActive\":%s,"
           "\"front\":%.1f,\"rear\":%.1f}",
           mode->mode(), mode->isArmed() ? "true" : "false",
           mode->isEmergencyStopped() ? "true" : "false",
           bus->driverOnline() ? "true" : "false",
           bus->servoOnline() ? "true" : "false", cameraOk ? "true" : "false",
           camera->ready() ? "true" : "false",
           bus->servoActive() ? "true" : "false",
           f.valid ? f.centimeters : -1, b.valid ? b.centimeters : -1);
  httpd_resp_set_type(r, "application/json");
  httpd_resp_set_hdr(r, "Cache-Control", "no-store");
  return httpd_resp_sendstr(r, json);
}
esp_err_t WebServerManager::stop(httpd_req_t *r) {
  bus->sendDrive(mode->mode(), false, DRIVE_STOP, 0);
  bus->sendServo(mode->mode(), false, 0, 0);
  mode->disarm();
  return httpd_resp_sendstr(r, "OK");
}
void WebServerManager::enforceTimeout() {
  if (mode->mode() == MODE_WEB && mode->isArmed() &&
      millis() - lastControlAt > WEB_TIMEOUT_MS) {
    mode->disarm();
    bus->sendDrive(MODE_WEB, false, DRIVE_STOP, 0);
    bus->sendServo(MODE_WEB, false, 0, 0);
  }
}
