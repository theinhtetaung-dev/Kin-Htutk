# ESP32-S3-CAM Main Controller

This firmware is the system controller. It starts in a stopped and disarmed state. It hosts the local dashboard, reads both ultrasonic sensors, streams the fixed camera, and sends checked commands to both Arduino Uno boards. Automatic driving uses ultrasonic distance readings; it does not move the camera or the servos.

Copy `WiFiSecrets.example.h` to `WiFiSecrets.h` and change the password. Access Point mode is the default. Connect to `Smart-Robot-Car`, then open `http://192.168.4.1`.

Use the ESP32 Arduino Core and select an ESP32-S3 board with PSRAM enabled. The exact board menu settings must be confirmed against the user's successful camera test because those files were not present in the repository.
