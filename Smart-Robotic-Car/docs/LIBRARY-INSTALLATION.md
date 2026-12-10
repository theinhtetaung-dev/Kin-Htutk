# Library installation

Use Arduino IDE 2.x. Install **Arduino AVR Boards**, **esp32 by Espressif Systems**, **Adafruit MPU6050**, **Adafruit Unified Sensor**, and the AFMotor library for the Adafruit Motor Shield V1. Wire, SoftwareSerial, Servo, WiFi, HTTP server, and esp_camera come from the board packages.

The repository did not contain exact previously tested package versions. Versions must therefore be confirmed by compilation and hardware tests. Start with the current stable releases. For ESP32 select the exact ESP32-S3 board, enable PSRAM, use an adequate app partition, and keep the verified 20 MHz camera XCLK.

