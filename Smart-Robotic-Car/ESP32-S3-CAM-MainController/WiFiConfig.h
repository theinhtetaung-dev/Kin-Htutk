#pragma once
#include <WiFi.h>
#if __has_include("WiFiSecrets.h")
#include "WiFiSecrets.h"
#else
#define WIFI_AP_PASSWORD "robot-car-setup"
#define WIFI_STA_SSID ""
#define WIFI_STA_PASSWORD ""
#endif
enum NetworkMode { NETWORK_ACCESS_POINT, NETWORK_STATION };
constexpr NetworkMode NETWORK_MODE = NETWORK_ACCESS_POINT;
constexpr const char *WIFI_AP_SSID = "Smart-Robot-Car";

