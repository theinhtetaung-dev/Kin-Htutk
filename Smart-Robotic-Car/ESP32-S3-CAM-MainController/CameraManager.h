#pragma once
#include <esp_camera.h>
class CameraManager {
public:
  bool begin();
  camera_fb_t *acquire(unsigned long timeoutMs = 100);
  void release(camera_fb_t *frame);
  bool ready() const { return initialized; }

private:
  bool initialized = false;
  SemaphoreHandle_t mutex = nullptr;
};
