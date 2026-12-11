# Uno four-motor controller

Upload to Uno 1. It is I2C address 0x08 and receives HC-05 data on A0/A1. It starts stopped and disarmed, controls four Mecanum wheels, and stops on Bluetooth or ESP32 timeout. Set each motor inversion flag in `Config.h` with wheels lifted.

Motor shield positions:

- M1 = Front Left
- M2 = Rear Left
- M3 = Front Right
- M4 = Rear Right

