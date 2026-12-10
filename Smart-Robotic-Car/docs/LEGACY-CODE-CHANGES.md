# Legacy code changes

Original files are copied unchanged under `Legacy-Code`. Production Nano driving keeps the original 2.0 acceleration threshold, speed mapping, command letters, and 100 ms interval. Nano servo keeps 100-sample calibration, low-pass filter, 5000/3000 hysteresis, and about 30 ms messages, adding a newline frame delimiter. Uno motor changes Mecanum strafe to configurable differential steering and removes dynamic `String` parsing. Uno servo uses the required pins D9/D10/D11, the standard Servo library, calibrated limits, framed validation, and local timeout safety.

