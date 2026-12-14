<div align="center">

# Smart Robotic Car

### Gesture control · Autonomous roaming · Browser driving · Live camera

<img src="assets/smart-robotics-scout-vehicle-hero.png" alt="Smart Robotic Scout Vehicle in a futuristic robotics laboratory" width="680">

[![Platform](https://img.shields.io/badge/platform-ESP32--S3%20%7C%20Arduino-0f766e?style=for-the-badge)](Smart-Robotic-Car/README.md)
[![Control](https://img.shields.io/badge/control-Gesture%20%7C%20Web-f97316?style=for-the-badge)](#operating-modes)
[![Environment](https://img.shields.io/badge/environment-Supervised%20Indoor-334155?style=for-the-badge)](#safety-first)

An indoor educational robotics platform built with an **ESP32-S3-CAM**, Arduino boards, ultrasonic sensors, Bluetooth, motors, servos, and a local web dashboard.

[Quick Start](#quick-start) · [Features](#features) · [Architecture](#system-architecture) · [Documentation](#documentation) · [Safety](#safety-first)

</div>

> [!IMPORTANT]
> This project is designed for supervised indoor learning and testing. It is not a road vehicle or a complete autonomous navigation system.

## Project at a glance

| Capability | What it provides |
|---|---|
| Gesture control | Drive the car and move its servo mechanism with two MPU6050 controllers. |
| Automatic roaming | Move in randomized paths, slow near obstacles, and reverse when blocked. |
| Web control | Drive from a phone or computer using touch controls or a keyboard. |
| Live camera | Stream video from the OV3660 camera to the local dashboard. |
| Safety controls | Start disarmed, stop on mode changes or communication loss, and provide a latched emergency stop. |
| Hardware diagnostics | Test motors, servos, Bluetooth, MPU6050, ultrasonic sensors, camera, and I2C independently. |

## Features

- **Three operating modes** for gesture, automatic, and browser-based control.
- **Local Wi-Fi dashboard** with drive controls, speed adjustment, camera positioning, and live video.
- **Obstacle-aware movement** using front and rear ultrasonic sensors.
- **Fail-safe behavior** for invalid sensor readings, stale messages, lost browser heartbeats, and controller timeouts.
- **Modular firmware** across five controller boards with dedicated hardware-test sketches.
- **Detailed documentation** for wiring, installation, calibration, testing, safety, and troubleshooting.

## Operating modes

| Mode | Control source | Main behavior |
|:---|:---|:---|
| **Manual** | Two Nano gesture controllers | Tilt one controller to drive and the other to move the servo mechanism. |
| **Automatic** | ESP32 and ultrasonic sensors | Roam in randomized directions and react conservatively to obstacles. |
| **Web** | Local browser dashboard | Drive, adjust speed, move the camera, and view the live stream. |

> [!NOTE]
> Automatic mode uses front and rear ultrasonic sensors. It does not use the camera for navigation and cannot detect every obstacle around the vehicle.

## System architecture

```mermaid
flowchart LR
    G1[Driving Gesture Controller] -->|Bluetooth| M[Arduino Uno<br/>Motor Controller]
    G2[Servo Gesture Controller] -->|Bluetooth| S[Arduino Uno<br/>Servo Controller]
    ESP[ESP32-S3-CAM<br/>Main Controller] -->|I2C| M
    ESP -->|I2C| S
    ESP --> CAM[OV3660 Camera]
    ESP --> US[Ultrasonic Sensors]
    WEB[Phone / Computer] <-->|Wi-Fi| ESP
```

| Controller | Responsibility |
|---|---|
| **ESP32-S3-CAM** | Wi-Fi dashboard, camera stream, ultrasonic sensing, operating modes, and automatic driving |
| **Arduino Uno — motors** | Controls the four DC motors |
| **Arduino Uno — servos** | Controls the three-servo mechanism |
| **Arduino Nano — driving** | Reads driving gestures and sends commands over Bluetooth |
| **Arduino Nano — servos** | Reads servo gestures and sends commands over Bluetooth |

The ESP32 communicates with the two Uno boards over separate I2C buses. Each Nano communicates with its matching Uno through an HC-05 Bluetooth link.

## Quick start

1. Install **Arduino IDE 2.x**.
2. Install the **Arduino AVR Boards** and **Espressif ESP32** board packages.
3. Install the **Adafruit MPU6050**, **Adafruit Unified Sensor**, and **AFMotor** libraries.
4. Copy `WiFiSecrets.example.h` to `WiFiSecrets.h` inside the ESP32 firmware folder and set a private Wi-Fi password.
5. Upload the matching production sketch to each of the five controller boards.
6. Verify wiring, common ground, voltage levels, motor power, and servo power.
7. Test each hardware subsystem before enabling full-system movement.
8. Connect to the `Smart-Robot-Car` Wi-Fi network and open `http://192.168.4.1`.
9. Select a mode and press **Arm** only after confirming the test area is safe.

Read the [complete setup and usage guide](Smart-Robotic-Car/README.md) before uploading firmware or powering the motors.

## Repository structure

```text
.
├── assets/                              README media
├── Smart-Robotic-Car/
│   ├── ESP32-S3-CAM-MainController/     Main controller firmware
│   ├── Arduino-Uno-4TTDC/               Four-motor firmware
│   ├── Arduino-Uno-3Servo/              Three-servo firmware
│   ├── Arduino-Nano-MPU-Driver/         Driving gesture firmware
│   ├── Arduino-Nano-MPU-Target/         Servo gesture firmware
│   ├── Website/                         Editable dashboard source
│   ├── Hardware-Tests/                  Standalone hardware tests
│   ├── docs/                            Technical and operating guides
│   ├── Legacy-Code/                     Preserved earlier sketches
│   └── README.md                        Complete setup and usage guide
├── Original/                            Original source snapshots
└── PRD.md                               Project requirements
```

## Documentation

| Get started | Build and connect | Operate and verify |
|---|---|---|
| [Complete user guide](Smart-Robotic-Car/README.md) | [Hardware connections](Smart-Robotic-Car/docs/HARDWARE-CONNECTIONS.md) | [Testing guide](Smart-Robotic-Car/docs/TESTING-GUIDE.md) |
| [Library installation](Smart-Robotic-Car/docs/LIBRARY-INSTALLATION.md) | [Communication protocol](Smart-Robotic-Car/docs/COMMUNICATION-PROTOCOL.md) | [Safety guide](Smart-Robotic-Car/docs/SAFETY-GUIDE.md) |
| [Upload guide](Smart-Robotic-Car/docs/UPLOAD-GUIDE.md) | [System architecture](Smart-Robotic-Car/docs/SYSTEM-ARCHITECTURE.md) | [Troubleshooting](Smart-Robotic-Car/docs/TROUBLESHOOTING.md) |
| [Bluetooth pairing](Smart-Robotic-Car/docs/BLUETOOTH-PAIRING.md) | [Hardware verification](Smart-Robotic-Car/docs/HARDWARE-VERIFICATION.md) | [Calibration guide](Smart-Robotic-Car/docs/CALIBRATION-GUIDE.md) |

## Safety first

> [!WARNING]
> Keep a physical power disconnect within reach and never leave the vehicle running without supervision.

- Raise the wheels off the floor during initial motor tests.
- Never connect a 5 V signal directly to an ESP32 GPIO pin.
- Use suitable external power supplies for motors and servos, and connect all grounds together.
- Keep people, pets, cables, stairs, and fragile objects away from the test area.
- Treat missing or stale sensor data as unsafe.
- Verify stopping behavior before placing the wheels on the floor.

Read the [safety guide](Smart-Robotic-Car/docs/SAFETY-GUIDE.md) before operating the car.

## Build verification

Run the included PowerShell build script after installing Arduino CLI, the required board cores, and libraries:

```powershell
.\Smart-Robotic-Car\scripts\compile_all.ps1
```

The script compiles all five production sketches. Physical stopping distance, motor direction, servo limits, camera integration, sensor reliability, and complete-system behavior must still be verified on the real hardware.

---

<div align="center">

Built for practical robotics learning at the **Myanmar Institute of Information Technology (MIIT)**.

</div>
