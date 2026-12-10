# Communication protocol

The ESP32 is I2C controller at 100 kHz. Uno motor is address `0x08`; Uno servo is `0x09`. All packets are packed, fixed length, and fit inside the AVR Wire buffer.

Control packet (9 bytes): version, type, sequence, mode, armed, primary command, secondary command, value, XOR checksum. The checksum is XOR of all earlier bytes. Version is 1. Types are command=1, heartbeat=2, emergency stop=3. Modes are IDLE=0, MANUAL=1, AUTO=2, WEB=3. Drive commands are stop=0, forward=1, backward=2, left=3, right=4. Servo primary and secondary are -1, 0, or 1; value 1 requests home.

Status packet (6 bytes): version, last sequence, active mode, armed, fault, XOR checksum. A wrong length, version, command, or checksum is rejected. I2C callbacks only copy bytes; actuator work happens in `loop()`. Both Uno boards stop and disarm after 600 ms without an ESP32 heartbeat.

