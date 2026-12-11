#include "CameraManager.h"
#include "CameraPins.h"
#include <Arduino.h>
bool CameraManager::begin() {
  if (initialized)
    return true;
  if (!mutex)
    mutex = xSemaphoreCreateMutex();
  if (!mutex)
    return false;
  camera_config_t c = {};
  c.ledc_channel = LEDC_CHANNEL_0;
  c.ledc_timer = LEDC_TIMER_0;
  c.pin_d0 = Y2_GPIO_NUM;
  c.pin_d1 = Y3_GPIO_NUM;
  c.pin_d2 = Y4_GPIO_NUM;
  c.pin_d3 = Y5_GPIO_NUM;
  c.pin_d4 = Y6_GPIO_NUM;
  c.pin_d5 = Y7_GPIO_NUM;
  c.pin_d6 = Y8_GPIO_NUM;
  c.pin_d7 = Y9_GPIO_NUM;
  c.pin_xclk = XCLK_GPIO_NUM;
  c.pin_pclk = PCLK_GPIO_NUM;
  c.pin_vsync = VSYNC_GPIO_NUM;
  c.pin_href = HREF_GPIO_NUM;
  c.pin_sccb_sda = SIOD_GPIO_NUM;
  c.pin_sccb_scl = SIOC_GPIO_NUM;
  c.pin_pwdn = PWDN_GPIO_NUM;
  c.pin_reset = RESET_GPIO_NUM;
  c.xclk_freq_hz = 20000000;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size = psramFound() ? FRAMESIZE_UXGA : FRAMESIZE_SVGA;
  c.jpeg_quality = psramFound() ? 10 : 12;
  c.fb_count = psramFound() ? 2 : 1;
  c.grab_mode = psramFound() ? CAMERA_GRAB_LATEST : CAMERA_GRAB_WHEN_EMPTY;
  c.fb_location = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  esp_err_t result = esp_camera_init(&c);
  if (result != ESP_OK) {
    Serial.printf("Camera initialization failed: 0x%x\n", result);
    return false;
  }
  sensor_t *s = esp_camera_sensor_get();
  if (s) {
    if (s->id.PID == OV3660_PID) {
      s->set_vflip(s, 1);
      s->set_brightness(s, 1);
      s->set_saturation(s, -2);
    }
    s->set_framesize(s, FRAMESIZE_QVGA);
  }
  return initialized = true;
}
bool CameraManager::end() {
  if (!initialized)
    return true;
  if (!mutex || xSemaphoreTake(mutex, pdMS_TO_TICKS(1000)) != pdTRUE)
    return false;
  esp_err_t result = esp_camera_deinit();
  if (result == ESP_OK)
    initialized = false;
  xSemaphoreGive(mutex);
  return result == ESP_OK;
}
camera_fb_t *CameraManager::acquire(unsigned long timeoutMs) {
  if (!initialized || xSemaphoreTake(mutex, pdMS_TO_TICKS(timeoutMs)) != pdTRUE)
    return nullptr;
  if (!initialized) {
    xSemaphoreGive(mutex);
    return nullptr;
  }
  camera_fb_t *f = esp_camera_fb_get();
  if (!f)
    xSemaphoreGive(mutex);
  return f;
}
void CameraManager::release(camera_fb_t *frame) {
  if (frame)
    esp_camera_fb_return(frame);
  if (mutex)
    xSemaphoreGive(mutex);
}
bool CameraManager::setResolution(framesize_t frameSize) {
  if (!initialized || xSemaphoreTake(mutex, pdMS_TO_TICKS(500)) != pdTRUE)
    return false;
  sensor_t *sensor = esp_camera_sensor_get();
  bool changed = sensor && sensor->set_framesize(sensor, frameSize) == 0;
  xSemaphoreGive(mutex);
  return changed;
}
