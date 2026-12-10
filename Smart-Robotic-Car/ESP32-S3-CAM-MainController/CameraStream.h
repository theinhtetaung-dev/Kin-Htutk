#pragma once
#include <esp_http_server.h>
#include "CameraManager.h"
class CameraStream{public:bool begin(CameraManager&camera);private:static esp_err_t streamHandler(httpd_req_t*request);static CameraManager*manager;httpd_handle_t server=nullptr;};

