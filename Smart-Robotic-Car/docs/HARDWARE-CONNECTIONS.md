# Hardware connections

All boards must share ground. Use the 8-channel level converter between ESP32 3.3 V signals and 5 V equipment.

| Function | ESP32 GPIO |
|---|---:|
| Camera XCLK | 15 |
| Camera SIOD / SIOC | 4 / 5 |
| Camera Y2..Y9 | 11, 9, 8, 10, 12, 18, 17, 16 |
| Camera VSYNC / HREF / PCLK | 6 / 7 / 13 |
| Uno 1 motor I2C SDA / SCL | 1 / 41 |
| Uno 2 servo I2C SDA / SCL | 38 / 39 |
| Front TRIG / ECHO | 42 / 47 |
| Rear TRIG / ECHO | 21 / 14 |

Level converter channels: A1/B1 and A2/B2 carry Uno 1 SDA/SCL; A3/B3 and A4/B4 carry Uno 2 SDA/SCL. The remaining bidirectional channels carry front and rear ultrasonic TRIG/ECHO. VA is ESP32 3.3 V. VB is regulated 5 V. Camera PWDN and RESET are not connected.

