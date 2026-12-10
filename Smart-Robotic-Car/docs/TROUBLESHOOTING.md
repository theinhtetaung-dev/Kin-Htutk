# Troubleshooting

If the camera shows an error, check the exact board selection, PSRAM, camera cable, verified pin map, and power. If I2C is offline, check common ground, level converter direction, pull-ups, addresses 0x08/0x09, and 100 kHz wiring. If motors run backward, change inversion flags. If servos jitter, use a separate stable supply, common ground, shorter wiring, and conservative pulse limits. If the page disconnects, reconnect to the local access point; the car should already have stopped and disarmed.

