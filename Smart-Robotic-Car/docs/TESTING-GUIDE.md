# Testing guide

Record PASS or FAIL for every step. Start with power off and wheels lifted.

1. Check separate supplies, common ground, and level conversion with a meter.
2. Upload `Test-4TTDC`; type `ENABLE` in Serial Monitor, then F/B/L/R/S. Confirm directions.
3. Upload `Test-3Servo`; type `ENABLE`, then 1/2/3. Confirm small safe movements.
4. Upload `Test-MPU6050` to each Nano and confirm changing readings.
5. Upload `Test-HC05-Nano` to the driving Nano and `Test-HC05-Uno` to the motor Uno. At 9600 baud, confirm the Uno receives every movement message and the Nano receives the matching `ACK` line.
6. Upload `Test-I2C-Scanner` to ESP32 and find 0x08 and 0x09.
7. Upload the Uno I2C tests separately and confirm their address response.
8. Upload `Test-Ultrasonic`; place a flat target at known distances. Invalid readings must not be treated as clear.
9. Run Test-Camera, then Test-Camera-I2C, Test-Camera-Ultrasonic, and Test-ESP32-FullIntegration in that order. Keep movement disabled.
10. Upload production firmware. Test the website while disarmed.
11. Test Manual, Web, then Automatic at low speed in a clear supervised area.
12. In every mode, test Bluetooth loss, browser close, Wi-Fi loss, ESP32 reset, Uno reset, disconnected I2C, missing echo, invalid commands, camera failure, rapid switching, Emergency Stop, and power interruption. Expected result is stop and disarm, never spontaneous movement.

