#pragma once
#include "AutoDriving.h"
#include "CameraManager.h"
#include "I2CManager.h"
#include "ModeManager.h"
#include "UltrasonicSensors.h"
#include <esp_http_server.h>
class WebServerManager {
public:
  bool begin(ModeManager &m, I2CManager &b, UltrasonicSensors &s,
             AutoDriving &a, CameraManager &camera);
  void enforceTimeout();
  void updateAutomaticMode(bool active);

private:
  static esp_err_t root(httpd_req_t *);
  static esp_err_t manifest(httpd_req_t *);
  static esp_err_t serviceWorker(httpd_req_t *);
  static esp_err_t appIcon(httpd_req_t *);
  static esp_err_t command(httpd_req_t *);
  static esp_err_t status(httpd_req_t *);
  static esp_err_t stop(httpd_req_t *);
  static bool setCameraActive(bool enabled);
  static bool setServoActive(bool enabled);
  static ModeManager *mode;
  static I2CManager *bus;
  static UltrasonicSensors *sensors;
  static AutoDriving *automatic;
  static CameraManager *camera;
  static bool cameraOk;
  static bool automaticServoActive;
  static SemaphoreHandle_t peripheralMutex;
  static unsigned long lastControlAt;
  static unsigned long lastAutomaticServoAttemptAt;
  httpd_handle_t server = nullptr;
};
