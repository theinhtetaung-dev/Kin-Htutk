#include "CameraStream.h"
CameraManager *CameraStream::manager = nullptr;
bool CameraStream::begin(CameraManager &camera) {
  manager = &camera;
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 81;
  config.ctrl_port = 32769;
  httpd_uri_t uri = {};
  uri.uri = "/stream";
  uri.method = HTTP_GET;
  uri.handler = streamHandler;
  if (httpd_start(&server, &config) != ESP_OK)
    return false;
  return httpd_register_uri_handler(server, &uri) == ESP_OK;
}
esp_err_t CameraStream::streamHandler(httpd_req_t *r) {
  static const char *type = "multipart/x-mixed-replace;boundary=frame";
  static const char *boundary = "\r\n--frame\r\n";
  char header[80];
  httpd_resp_set_type(r, type);
  httpd_resp_set_hdr(r, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_hdr(r, "Cache-Control", "no-store");
  while (true) {
    camera_fb_t *f = manager->acquire(200);
    if (!f)
      return ESP_FAIL;
    int n = snprintf(header, sizeof(header),
                     "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                     f->len);
    esp_err_t result = httpd_resp_send_chunk(r, boundary, strlen(boundary));
    if (result == ESP_OK)
      result = httpd_resp_send_chunk(r, header, n);
    if (result == ESP_OK)
      result = httpd_resp_send_chunk(r, (const char *)f->buf, f->len);
    manager->release(f);
    if (result != ESP_OK)
      return result;
    vTaskDelay(1);
  }
}
