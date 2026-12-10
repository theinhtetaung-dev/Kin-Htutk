# Upload guide

1. Disconnect actuator power. Keep USB ground connected safely.
2. Open a firmware folder whose name matches its `.ino` file.
3. Select Nano with the correct processor/bootloader for both Nano projects, Uno for both Uno projects, and the matching ESP32-S3 board for the camera project.
4. Select the correct port and upload one board at a time.
5. For ESP32, enable PSRAM and copy `WiFiSecrets.example.h` to `WiFiSecrets.h` first.
6. Reconnect actuator power only after the test guide passes.

