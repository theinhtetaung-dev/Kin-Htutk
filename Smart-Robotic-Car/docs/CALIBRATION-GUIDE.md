# Calibration guide

Lift the wheels. Set motor inversion values in Uno motor `Config.h` until forward moves every wheel forward. Set pan, tilt, home, pulse width, and inversion values in Uno servo `Config.h` without forcing a servo against a stop. Start with 1000–2000 microseconds. Measure real stopping distance on the floor at low speed and increase thresholds in ESP32 `Config.h` as needed. Test red detection under controlled light and change its thresholds only after observing sample frames.

