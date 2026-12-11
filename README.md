# Smart Robotic Car

An indoor educational robot car built with an ESP32-S3-CAM, two Arduino Uno boards, two Arduino Nano gesture controllers, ultrasonic sensors, Bluetooth, motors, and servos.

The car supports gesture control, random automatic roaming with obstacle protection, browser-based driving, and live camera streaming through a local web dashboard.

> This project is for supervised indoor learning and testing. It is not a road vehicle or a complete autonomous navigation system.

## Features

- **Manual mode** — drive and control the servo mechanism with two MPU6050 gesture controllers.
- **Automatic mode** — roam in random directions, adjust speed near obstacles, reverse when blocked, and stop when sensor data is invalid.
- **Web mode** — drive from a phone or computer with on-screen controls or a keyboard.
- **Live camera** — stream video from the OV3660 camera to the local dashboard.
- **Safety controls** — start disarmed, stop during mode changes, enforce communication timeouts, and provide a latched emergency stop.
- **Hardware tests** — test motors, servos, Bluetooth, MPU6050 sensors, ultrasonic sensors, the camera, and I2C integration separately.

## Operating Modes

| Mode | Control source | Main behavior |
|---|---|---|
| Manual | Two Nano gesture controllers | Tilt one controller to drive and the other to move the servo mechanism. |
| Automatic | ESP32 and ultrasonic sensors | Move forward for a random duration, make random left or right turns, and react safely to obstacles. |
| Web | Local browser dashboard | Drive, adjust speed, move the camera, and view the live stream. |

Automatic mode uses front and rear ultrasonic sensors. It does not use the camera for navigation and cannot detect every obstacle around the car.

## System Overview

| Controller | Responsibility |
|---|---|
| ESP32-S3-CAM | Main controller, Wi-Fi dashboard, camera stream, ultrasonic sensing, operating modes, and automatic driving |
| Arduino Uno motor controller | Controls the four DC motors |
| Arduino Uno servo controller | Controls the three-servo mechanism |
| Arduino Nano driving controller | Reads driving gestures and sends commands over Bluetooth |
| Arduino Nano servo controller | Reads servo gestures and sends commands over Bluetooth |

The ESP32 communicates with the two Uno boards over separate I2C buses. Each Nano communicates with its matching Uno through an HC-05 Bluetooth link.

## Repository Layout

```text
.
|-- Smart-Robotic-Car/
|   |-- ESP32-S3-CAM-MainController/  Main controller firmware
|   |-- Arduino-Uno-4TTDC/            Four-motor firmware
|   |-- Arduino-Uno-3Servo/           Three-servo firmware
|   |-- Arduino-Nano-MPU-Driver/      Driving gesture firmware
|   |-- Arduino-Nano-MPU-Target/      Servo gesture firmware
|   |-- Website/                       Editable dashboard source
|   |-- Hardware-Tests/                Standalone hardware tests
|   |-- docs/                          Setup, safety, testing, and protocol guides
|   |-- Legacy-Code/                   Preserved earlier sketches
|   `-- README.md                      Complete setup and usage guide
|-- Original/                          Original source snapshots
`-- PRD.md                             Original project requirements
```

## Quick Start

1. Install Arduino IDE 2.x.
2. Install the Arduino AVR Boards and Espressif ESP32 board packages.
3. Install the Adafruit MPU6050, Adafruit Unified Sensor, and AFMotor libraries.
4. Copy `WiFiSecrets.example.h` to `WiFiSecrets.h` in the ESP32 firmware folder and set a private Wi-Fi password.
5. Upload the matching production sketch to each of the five controller boards.
6. Verify the wiring, common ground, voltage levels, motor power, and servo power.
7. Test each hardware subsystem before enabling full-system movement.
8. Connect to the `Smart-Robot-Car` Wi-Fi network and open `http://192.168.4.1`.
9. Select a mode and press **Arm** only after confirming that the test area is safe.

See the [complete setup and usage guide](Smart-Robotic-Car/README.md) before uploading firmware or powering the motors.

## Documentation

- [User guide](Smart-Robotic-Car/docs/USER-GUIDE.md)
- [Hardware connections](Smart-Robotic-Car/docs/HARDWARE-CONNECTIONS.md)
- [Library installation](Smart-Robotic-Car/docs/LIBRARY-INSTALLATION.md)
- [Upload guide](Smart-Robotic-Car/docs/UPLOAD-GUIDE.md)
- [Bluetooth pairing](Smart-Robotic-Car/docs/BLUETOOTH-PAIRING.md)
- [Calibration guide](Smart-Robotic-Car/docs/CALIBRATION-GUIDE.md)
- [Testing guide](Smart-Robotic-Car/docs/TESTING-GUIDE.md)
- [Safety guide](Smart-Robotic-Car/docs/SAFETY-GUIDE.md)
- [Troubleshooting](Smart-Robotic-Car/docs/TROUBLESHOOTING.md)
- [System architecture](Smart-Robotic-Car/docs/SYSTEM-ARCHITECTURE.md)
- [Communication protocol](Smart-Robotic-Car/docs/COMMUNICATION-PROTOCOL.md)
- [Hardware verification status](Smart-Robotic-Car/docs/HARDWARE-VERIFICATION.md)

## Safety

- Raise the wheels off the floor during initial motor tests.
- Keep a physical power disconnect within reach.
- Never connect a 5 V signal directly to an ESP32 GPIO pin.
- Use suitable external power supplies for motors and servos, and connect all grounds together.
- Keep people, pets, cables, stairs, and fragile objects away from the test area.
- Treat missing or stale sensor data as unsafe.
- Do not leave the car running without supervision.

Read the [safety guide](Smart-Robotic-Car/docs/SAFETY-GUIDE.md) before operating the car.

## Build Verification

The repository includes `Smart-Robotic-Car/scripts/compile_all.ps1` for compiling all five production sketches with Arduino CLI. Board cores and required libraries must be installed before running it.

Physical behavior, stopping distance, motor direction, servo limits, camera integration, and sensor reliability must still be verified on the actual hardware.
