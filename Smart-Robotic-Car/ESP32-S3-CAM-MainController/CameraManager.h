#pragma once
#include <esp_camera.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
class CameraManager {
public:
  bool begin();
  bool end();
  camera_fb_t *acquire(unsigned long timeoutMs = 100);
  void release(camera_fb_t *frame);
  bool setResolution(framesize_t frameSize);
  bool ready() const { return initialized; }

private:
  bool initialized = false;
  SemaphoreHandle_t mutex = nullptr;
};
