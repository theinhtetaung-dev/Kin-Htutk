#pragma once
#include <esp_http_server.h>
#include "ModeManager.h"
#include "I2CManager.h"
#include "UltrasonicSensors.h"
#include "AutoDriving.h"
class WebServerManager{public:bool begin(ModeManager&m,I2CManager&b,UltrasonicSensors&s,AutoDriving&a,bool cameraReady);void enforceTimeout();private:static esp_err_t root(httpd_req_t*);static esp_err_t command(httpd_req_t*);static esp_err_t status(httpd_req_t*);static esp_err_t stop(httpd_req_t*);static ModeManager*mode;static I2CManager*bus;static UltrasonicSensors*sensors;static AutoDriving*automatic;static bool cameraOk;static unsigned long lastControlAt;httpd_handle_t server=nullptr;};

