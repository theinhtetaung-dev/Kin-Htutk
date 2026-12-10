# Uno four-motor controller

Upload to Uno 1. It is I2C address 0x08 and receives HC-05 data on A0/A1. It starts stopped and disarmed, uses differential steering, and stops on Bluetooth or ESP32 timeout. Set each motor inversion flag in `Config.h` with wheels lifted.

