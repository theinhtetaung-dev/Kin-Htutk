# ESP32-S3-CAM Main Controller

This firmware is the system controller. It starts in a stopped and disarmed state. It hosts the local dashboard, reads both ultrasonic sensors, streams the fixed camera, and sends checked commands to both Arduino Uno boards. Automatic driving uses ultrasonic distance readings; it does not move the camera or the servos.

At startup only the motor I2C bus is active. The camera and servo I2C bus start off. Camera and servo operation are mutually exclusive: enabling either one safely stops and releases the other first. The dashboard asks for confirmation before it replaces an active camera with the servo bus, or an active servo bus with the camera.

The motor Uno uses the ESP32 I2C bus on GPIO 1/41 at address `0x08`. The servo Uno uses the separate I2C bus on GPIO 38/39 at address `0x09`. Both buses run at 10 kHz with a 100 ms timeout to match the verified hardware test.

Copy `WiFiSecrets.example.h` to `WiFiSecrets.h` and change the password. Access Point mode is the default. Connect to `Smart-Robot-Car`, then open `http://192.168.4.1`.

Use the ESP32 Arduino Core and select an ESP32-S3 board with PSRAM enabled. The exact board menu settings must be confirmed against the user's successful camera test because those files were not present in the repository.
