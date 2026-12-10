# Hardware connections

All boards must share ground. Use the 8-channel level converter between ESP32 3.3 V signals and 5 V equipment.

| Function | ESP32 GPIO |
|---|---:|
| Camera XCLK | 15 |
| Camera SIOD / SIOC | 4 / 5 |
| Camera Y2..Y9 | 11, 9, 8, 10, 12, 18, 17, 16 |
| Camera VSYNC / HREF / PCLK | 6 / 7 / 13 |
| Arduino I2C SDA / SCL | 1 / 41 |
| Front TRIG / ECHO | 42 / 47 |
| Rear TRIG / ECHO | 21 / 14 |

Level converter channels: A1/B1 is I2C SDA to both Uno A4 pins; A2/B2 is I2C SCL to both Uno A5 pins; A3/B3 front TRIG; A4/B4 front ECHO; A5/B5 rear TRIG; A6/B6 rear ECHO. VA is ESP32 3.3 V. VB is regulated 5 V. Camera PWDN and RESET are not connected.

