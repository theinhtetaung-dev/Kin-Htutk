# MASTER PROMPT — SMART ROBOTIC CAR SYSTEM UPGRADE

## 1. Your Role

Act as a senior embedded systems engineer, Arduino developer, ESP32 developer, robotics engineer, and frontend web developer.

Upgrade my existing gesture-controlled robotic car into a complete three-mode robotic system.

Do not rebuild the entire project unnecessarily. Analyze my existing source code, preserve working functionality, fix existing problems, and integrate the new features.

Work directly inside my project repository. Create all required folders and files, implement the code, check compatibility, compile the firmware where possible, and provide complete documentation.

Do not just provide examples or explain how to implement the system. Create the actual project files.

---

## 2. Project Objectives

The existing system already supports manual gesture control for driving and controlling three servos.

Upgrade it to support:

### Mode 1 — Manual Gesture Control

- Gesture-based car driving.
- Gesture-based pan and tilt control.
- Two independent handheld gesture controllers.
- Bluetooth communication using HC-05 modules.
- Driving and servo control working simultaneously.

### Mode 2 — Automatic Mode

- Automatic car driving.
- Front and rear obstacle detection.
- Basic obstacle avoidance.
- Camera-based red paper detection.
- Automatic camera-only alignment with a red paper marker.
- Stop movement when an unsafe condition occurs.

### Mode 3 — Web-Based Control

- Drive the car using a website.
- Control the camera pan and tilt using the website.
- View the live camera feed.
- View front and rear obstacle distances.
- Change between the three operating modes.
- Provide an emergency stop function.

This is an educational indoor robotic vehicle. Automatic camera alignment must use a camera-only mount with no laser or hazardous emitter attached. Do not implement laser activation or automated laser pointing.

---

## 3. Existing Source Code

Locate and carefully analyze these four existing files:

1. `realtmieTestingNano.ino`
2. `realtmieTestingUno.ino`
3. `realtmieTestingNanoTarget.ino`
4. `realtmieTestingUnoTarget.ino`

Preserve original copies inside the Legacy-Code folder.

Do not overwrite or delete the original files.

### Existing Nano Driving Logic

The existing driving controller uses:

- Arduino Nano
- MPU6050
- SoftwareSerial
- Adafruit MPU6050 library
- Bluetooth baud rate: 9600

The existing Bluetooth commands are:

- F = Forward
- B = Backward
- L = Left
- R = Right
- S = Stop

Each message contains a command followed by a speed value from 0 to 255 and a newline.

Examples:

- F150
- B120
- L180
- R180
- S0

Preserve compatibility with this command format.

Preserve the existing gesture mapping, acceleration threshold of 2.0, speed calculation, and 100 ms transmission interval unless a documented improvement is necessary.

### Existing Nano Servo Controller Logic

The existing controller uses:

- Arduino Nano
- MPU6050
- HC-05
- SoftwareSerial
- MPU6050 I2C address 0x68

Preserve:

- Startup calibration using 100 samples.
- Low-pass filtering.
- Movement threshold of 5000.
- Stop threshold of 3000.
- Gesture hysteresis.
- Approximately 30 ms command interval.

Existing horizontal commands:

- I = Increase
- D = Decrease
- S = Stop

Existing vertical commands:

- U = Up
- d = Down
- s = Stop

Example command pairs:

- IU
- Ds
- SU
- Ss

Commands are case-sensitive.

Improve the receiver parser so that corrupted or incomplete Bluetooth messages cannot cause uncontrolled movement.

If the communication format must change, update both sender and receiver and document the change.

---

## 4. Hardware Inventory

Use my existing hardware.

| Component | Quantity |
|---|---:|
| Arduino Uno | 2 |
| Arduino Nano | 2 |
| ESP32-S3-CAM | 1 |
| Camera module, reported as OV3660 | 1 |
| MPU6050 | 2 |
| HC-05 Bluetooth module | 4 |
| L293D Motor Driver Shield | 1 |
| TT DC Motor | 4 |
| 180-degree positional servo | 3 |
| HC-SR04 Ultrasonic Sensor | 2 |
| 8-channel logic level converter | 1 |
| External power supplies | As required |

Do not replace the Arduino boards or motor driver with different hardware.

Do not require additional components unless they are electrically necessary.

---

## 5. Exact Hardware Connections

Use the following wiring as the primary hardware specification.

### 5.1 Arduino Nano — Driving Gesture Controller

| Component Pin | Arduino Nano Pin |
|---|---|
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| HC-05 TXD | D2 |
| HC-05 RXD | D3 |
| GND | GND |

Use SoftwareSerial with RX = D2 and TX = D3.

### 5.2 Arduino Nano — Servo Gesture Controller

| Component Pin | Arduino Nano Pin |
|---|---|
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| HC-05 TXD | D2 |
| HC-05 RXD | D3 |
| GND | GND |

Use SoftwareSerial with RX = D2 and TX = D3.

The HC-05 modules for the two gesture controllers are separate Bluetooth devices.

### 5.3 Arduino Uno 1 — Driving Controller

Hardware:

- Arduino Uno
- L293D Motor Driver Shield
- Four TT DC motors
- HC-05
- I2C communication with ESP32

| Component Pin | Arduino Uno 1 Pin |
|---|---|
| HC-05 RXD | A1 |
| HC-05 TXD | A0 |
| I2C SDA | A4 |
| I2C SCL | A5 |

Use:

- SoftwareSerial RX = A0
- SoftwareSerial TX = A1
- AFMotor library for the L293D V1 Motor Driver Shield
- Wire library for I2C

Do not use the Adafruit Motor Shield V2 library.

Motor assignment from the original code:

- M1 = Front Left
- M2 = Front Right
- M3 = Rear Left
- M4 = Rear Right

Provide configurable motor direction inversion because the physical motors may be mounted in opposite directions.

### 5.4 Arduino Uno 2 — Three-Servo Controller

| Component Pin | Arduino Uno 2 Pin |
|---|---|
| HC-05 RXD | D3 |
| HC-05 TXD | D2 |
| Servo 1 signal | D9 |
| Servo 2 signal | D10 |
| Servo 3 signal | D11 |
| I2C SDA | A4 |
| I2C SCL | A5 |

Use:

- SoftwareSerial RX = D2
- SoftwareSerial TX = D3
- A compatible Arduino servo library
- Wire library

The old source code uses AltSoftSerial and ServoTimer2 with different pins.

Do not blindly reuse those pin assignments.

Check timer conflicts, interrupt timing, SoftwareSerial compatibility, I2C reliability, and servo jitter.

Servo functions:

- Servo 1 = Lower horizontal servo
- Servo 2 = Upper horizontal servo
- Servo 3 = Vertical tilt servo

Servo 1 and Servo 2 form a logical horizontal movement range of 0 to 360 degrees.

Servo 3 provides a logical vertical range of 0 to 180 degrees.

Treat these as requested logical ranges, not guaranteed physical movement ranges.

Use configurable mechanical limits, safe startup positions, calibrated pulse widths, and smooth movement.

Do not assume that every servo supports pulse widths of 750–2250 microseconds.

### 5.5 ESP32-S3-CAM and Logic Level Converter

Power connections:

| Level Converter Pin | Connection |
|---|---|
| VA | ESP32 3.3V |
| VB | Arduino Uno 1 regulated 5V |
| OE | ESP32 3.3V |
| GND | Common GND |

Signal connections:

| ESP32-S3 Pin | Level Converter |
|---|---|
| GPIO1 | A1 |
| GPIO41 | A2 |
| GPIO38 | A3 |
| GPIO39 | A4 |
| GPIO42 | A5 |
| GPIO47 | A6 |
| GPIO21 | A7 |
| GPIO14 | A8 |

High-voltage side:

| Level Converter | Connection |
|---|---|
| B1 | Arduino Uno 1 A4 (SDA) |
| B2 | Arduino Uno 1 A5 (SCL) |
| B3 | Arduino Uno 2 A4 (SDA) |
| B4 | Arduino Uno 2 A5 (SCL) |
| B5 | Front ultrasonic TRIG |
| B6 | Front ultrasonic ECHO |
| B7 | Rear ultrasonic TRIG |
| B8 | Rear ultrasonic ECHO |

Therefore, the requested ESP32 peripheral pin configuration is:

- Uno 1 I2C SDA = GPIO1
- Uno 1 I2C SCL = GPIO41
- Uno 2 I2C SDA = GPIO38
- Uno 2 I2C SCL = GPIO39
- Front TRIG = GPIO42
- Front ECHO = GPIO47
- Rear TRIG = GPIO21
- Rear ECHO = GPIO14

All components share a common ground.

The servos and motors use suitable external power supplies.

Never connect a 5V signal directly to an ESP32 GPIO.

Check that Arduino TX signals are reduced to an appropriate voltage before entering the HC-05 RXD pins.

Do not connect two independent regulated 5V supply outputs directly together.

### 5.6 Hardware Verification — Mandatory

Before implementing the final ESP32 firmware:

- Identify the exact ESP32-S3-CAM board and board revision.
- Verify the camera sensor model.
- Verify the complete camera pin mapping.
- Check whether GPIO1, GPIO41, GPIO42, GPIO47, GPIO21, or GPIO14 is already used by the camera or another onboard component.
- Check camera SCCB and I2C controller compatibility.
- Verify that the logic level converter supports open-drain I2C communication.
- Check I2C pull-ups, wiring length, and power sequencing.
- Check HC-SR04 signal voltage compatibility.
- Check the L293D current rating against motor startup and stall current.
- Check servo power supply capacity.

Do not guess the camera pin mapping from the ESP32-S3-WROOM-1 module name.

If the exact camera mapping is unavailable, create a separate configuration file and clearly mark the missing information.

Provide a safe ESP32 build configuration that can test Wi-Fi, I2C, and ultrasonic sensors without enabling an unverified camera configuration.

Do not silently change my wiring.

If a wiring change is necessary, explain the exact reason and provide the smallest possible change in HARDWARE-VERIFICATION.md.

Continue implementing all independent features even if the exact camera configuration is not available.

---

## 6. Overall System Architecture

ESP32-S3-CAM must be the main system controller.

Arduino Uno 1 must control the DC motors.

Arduino Uno 2 must control the three servos.

The two Arduino Nano boards must remain the handheld gesture controllers.

Communication architecture:

    Nano Driving
        -> HC-05 Bluetooth
        -> Arduino Uno 1
        -> L293D Shield
        -> Four DC Motors

    Nano Servo Controller
        -> HC-05 Bluetooth
        -> Arduino Uno 2
        -> Three Servos

    Phone or Laptop
        -> Wi-Fi
        -> ESP32-S3-CAM

    ESP32-S3-CAM
        -> Logic Level Converter
        -> Shared I2C Bus
        -> Arduino Uno 1
        -> Arduino Uno 2

    Front and Rear Ultrasonic Sensors
        -> Logic Level Converter
        -> ESP32-S3-CAM

The ESP32 manages operating modes, safety conditions, automatic driving decisions, camera detection, web commands, and system status.

---

## 7. I2C Communication

Use the existing shared I2C connection.

Assign:

- ESP32 = I2C Controller
- Arduino Uno 1 = I2C Peripheral, address 0x08
- Arduino Uno 2 = I2C Peripheral, address 0x09

Start with an I2C clock frequency of 100 kHz. Use a lower supported frequency if hardware testing shows instability.

Implement one consistent communication protocol shared by all three boards.

The protocol must support:

- Protocol version
- Operating mode
- Arm and disarm state
- Driving commands
- Motor speed
- Servo movement commands
- Servo stop commands
- Emergency stop
- Heartbeat
- Status response
- Communication errors

Use compact, validated messages suitable for Arduino Uno memory limitations.

Include message-length validation, command validation, sequence handling, and error detection.

Respect the AVR Wire library buffer limit.

Keep I2C callbacks short.

Do not perform motor movement, servo movement, long calculations, Serial printing, or delays inside I2C callbacks.

Store received commands safely and process them in the main loop.

Handle shared state correctly between interrupt callbacks and the main loop.

Provide a complete communication specification in docs/COMMUNICATION-PROTOCOL.md.

Provide an I2C scanner test.

---

## 8. Operating Mode Management

Use a centralized mode manager.

Define:

- IDLE = 0
- MANUAL = 1
- AUTO = 2
- WEB = 3

IDLE is a safe internal state, not an additional user operating mode.

At startup:

- All DC motors must remain stopped.
- Servo movement must remain disabled until initialization is complete.
- The system must start disarmed.
- No automatic movement is allowed after a restart.
- The web dashboard must show the current system status.

The website is the primary interface for selecting operating modes.

### Mode Priority

1. Emergency stop
2. Critical system faults
3. Obstacle safety
4. Communication timeout
5. Active operating mode

Only the active mode may control the motors and servos.

### Mode Switching

When changing modes:

1. Stop all DC motors.
2. Stop servo movement and hold a safe position.
3. Clear previous commands.
4. Disarm the system.
5. Send the new mode to both Arduino Uno boards.
6. Verify communication and mode status from both boards.
7. Wait for an explicit enable action and fresh valid commands.

Never allow Bluetooth, web, and automatic commands to compete for actuator control.

Never automatically fall back to another moving mode after a connection failure.

If mode switching fails, enter IDLE.

---

## 9. Mode 1 — Manual Gesture Control

Preserve the existing two-controller gesture system.

### Driving

The Nano Driving controller reads MPU6050 acceleration data and sends Bluetooth commands to Arduino Uno 1.

Arduino Uno 1 receives commands and controls all four TT motors.

Required actions:

- Forward
- Backward
- Turn left
- Turn right
- Stop
- Variable speed

The old code uses Mecanum strafe logic.

The current project is assumed to use ordinary wheels driven by four TT motors.

Implement differential steering for ordinary wheels.

If Mecanum wheels are actually installed, provide a clearly documented optional Mecanum configuration.

Preserve the original motor assignments and make steering direction configurable.

### Servo Control

The second Nano reads its MPU6050 and sends gesture commands to Arduino Uno 2.

Arduino Uno 2 controls the three servos according to the active gesture commands.

Preserve calibration, filtering, hysteresis, and smooth incremental movement.

Provide independently configurable servo direction inversion and mechanical movement limits.

### Bluetooth Safety

- Stop DC motors when valid Bluetooth commands stop arriving.
- Stop incremental servo movement when Bluetooth commands stop arriving.
- Reject invalid commands.
- Require neutral controls after reconnection before allowing movement.
- Do not replay commands received in another mode.
- Keep Bluetooth pairing instructions separate from runtime firmware.

Use approximately 300–500 ms as an initial driving timeout and preserve the original 200 ms servo-command timeout where practical.

Document and make these values configurable.

The ESP32 must remain able to enforce emergency stop and obstacle protection in Manual Mode.

---

## 10. Mode 2 — Automatic Mode

Implement automatic driving and camera-only red marker detection as separate subsystems.

Both must operate without blocking each other.

### 10.1 Automatic Driving

Use the front and rear HC-SR04 ultrasonic sensors.

Requirements:

- Read front and rear distances.
- Validate readings.
- Filter unstable readings.
- Detect stale or missing sensor data.
- Avoid ultrasonic cross-talk by scheduling measurements separately.
- Use bounded measurement timeouts.
- Move forward only when the front path is sufficiently clear.
- Never reverse when the rear path is blocked or its distance is unknown.
- Stop when a safe direction cannot be confirmed.
- Perform only conservative, low-speed obstacle avoidance in a supervised indoor environment.

Suggested initial configurable parameters:

- Front obstacle threshold: 30 cm
- Rear obstacle threshold: 30 cm
- Clear-distance threshold: 40 cm
- Automatic driving speed: 120 out of 255

These are starting test values, not guaranteed safe values.

Calibrate actual stopping distance before enabling automatic driving.

Two ultrasonic sensors do not provide reliable side coverage. Do not claim full collision avoidance or safe autonomous navigation.

Implement the automatic driving logic using a non-blocking state machine.

Include separate controls to enable and disable automatic driving.

### 10.2 Red Paper Camera Detection

Use the ESP32-S3 camera to detect a bright red paper marker in a controlled demonstration area.

Use lightweight color-based image processing appropriate for the ESP32-S3.

Do not require cloud APIs, internet access, external AI services, or unnecessary machine learning models.

Provide:

- Configurable red-color detection settings.
- Camera initialization status.
- Marker detected or not detected status.
- Detection visualization in the camera preview.
- Detection confidence or a clearly labeled color-match quality metric.
- Graceful handling of poor lighting and missing frames.

Implement camera-only pan and tilt alignment for the educational demonstration using a non-emitting camera mount.

Keep all laser pointers and hazardous emitters physically disconnected and removed from the moving camera mount during testing.

When the marker is lost, stop automatic camera movement.

Camera processing must not delay motor safety checks, obstacle detection, or emergency stop processing.

Provide a separate control to enable and disable the camera demonstration.

If camera initialization fails, keep camera-dependent features disabled and allow independent features to be tested safely.

---

## 11. Mode 3 — Web-Based Driving and Servo Control

Create a responsive website that runs locally on the ESP32.

The website must work on:

- Android phones
- iPhones
- Windows laptops
- macOS laptops
- Tablets

Use the ESP32 Wi-Fi Access Point mode by default.

The system must not require an internet connection.

Suggested defaults:

- Wi-Fi SSID: Smart-Robot-Car
- IP address: 192.168.4.1
- Wi-Fi password: Configurable in the ESP32 settings

Print the actual access point IP address in the Serial Monitor.

Optionally support connecting to an existing Wi-Fi router.

Do not require a cloud server, database, Firebase, Supabase, or external hosting.

### 11.1 Website Design

Create a clean, modern, mobile-friendly robotics dashboard.

Use HTML, CSS, and vanilla JavaScript.

Avoid unnecessary frameworks and heavy dependencies.

Include:

- Project name
- Current operating mode
- Mode selector
- System connection status
- Motor controller connection status
- Servo controller connection status
- Camera connection status
- Front obstacle distance
- Rear obstacle distance
- Live camera preview
- Arm and disarm buttons
- Emergency stop button

### 11.2 Driving Controls

Provide:

- Forward button
- Backward button
- Left button
- Right button
- Stop button
- Speed slider
- Current speed display

Use press-and-hold movement controls.

When the user releases a movement button, the car must stop.

Support keyboard controls:

- W or Up Arrow = Forward
- S or Down Arrow = Backward
- A or Left Arrow = Left
- D or Right Arrow = Right
- Space = Stop

Handle mouse, touch, and keyboard input correctly.

Prevent movement commands from accumulating.

### 11.3 Camera and Servo Controls

Provide:

- Pan left
- Pan right
- Tilt up
- Tilt down
- Stop movement
- Return to a calibrated safe home position
- Current logical horizontal angle
- Current logical vertical angle

Respect calibrated mechanical limits.

Stop incremental movement when a button is released.

These controls must operate a non-emitting camera mount.

### 11.4 Web Communication

Choose a lightweight local communication method compatible with the selected ESP32 Arduino Core version.

WebSocket or carefully designed HTTP communication is acceptable.

Implement:

- Command validation
- Heartbeat
- Connection timeout
- Live status updates
- Reconnection handling
- Single active control session
- Protection against stale commands
- Server-side mode enforcement

Do not rely only on the browser for safety.

Stop web-controlled movement if:

- Wi-Fi disconnects.
- The browser closes.
- The page becomes inactive.
- A movement button is released.
- The control session expires.
- Heartbeat messages stop arriving.
- Emergency stop is activated.

Camera streaming must not block control requests.

Do not expose the dashboard to the public internet.

### 11.5 Website Deployment

Keep the editable website files inside Website/.

Provide a simple build or synchronization script that embeds the website into the ESP32 firmware or prepares an appropriate local filesystem image.

Prefer a workflow where the user can upload the ESP32 sketch and open the website without a separate hosting setup.

Do not require external CDN resources.

Provide a clearly labeled browser-only simulation mode for UI testing without connected hardware.

Simulation mode must never claim that real hardware is connected.

---

## 12. Required Project Folder Structure

Create this organized repository structure:

    Smart-Robotic-Car/
    |
    |-- Arduino-Nano-MPU-Driver/
    |   |-- Arduino-Nano-MPU-Driver.ino
    |   |-- Config.h
    |   `-- README.md
    |
    |-- Arduino-Nano-MPU-Target/
    |   |-- Arduino-Nano-MPU-Target.ino
    |   |-- Config.h
    |   `-- README.md
    |
    |-- Arduino-Uno-4TTDC/
    |   |-- Arduino-Uno-4TTDC.ino
    |   |-- Config.h
    |   |-- MotorControl.h
    |   |-- MotorControl.cpp
    |   |-- Protocol.h
    |   `-- README.md
    |
    |-- Arduino-Uno-3Servo/
    |   |-- Arduino-Uno-3Servo.ino
    |   |-- Config.h
    |   |-- ServoControl.h
    |   |-- ServoControl.cpp
    |   |-- Protocol.h
    |   `-- README.md
    |
    |-- ESP32-S3-CAM-MainController/
    |   |-- ESP32-S3-CAM-MainController.ino
    |   |-- Config.h
    |   |-- CameraPins.h
    |   |-- Protocol.h
    |   |-- ModeManager.h
    |   |-- ModeManager.cpp
    |   |-- I2CManager.h
    |   |-- I2CManager.cpp
    |   |-- UltrasonicSensors.h
    |   |-- UltrasonicSensors.cpp
    |   |-- AutoDriving.h
    |   |-- AutoDriving.cpp
    |   |-- CameraManager.h
    |   |-- CameraManager.cpp
    |   |-- RedMarkerDetection.h
    |   |-- RedMarkerDetection.cpp
    |   |-- WebServerManager.h
    |   |-- WebServerManager.cpp
    |   |-- WebAssets.h
    |   `-- README.md
    |
    |-- Website/
    |   |-- index.html
    |   |-- style.css
    |   |-- script.js
    |   `-- README.md
    |
    |-- Hardware-Tests/
    |   |-- Test-4TTDC/
    |   |   `-- Test-4TTDC.ino
    |   |-- Test-3Servo/
    |   |   `-- Test-3Servo.ino
    |   |-- Test-MPU6050/
    |   |   `-- Test-MPU6050.ino
    |   |-- Test-HC05/
    |   |   `-- Test-HC05.ino
    |   |-- Test-I2C-Scanner/
    |   |   `-- Test-I2C-Scanner.ino
    |   |-- Test-I2C-Uno1/
    |   |   `-- Test-I2C-Uno1.ino
    |   |-- Test-I2C-Uno2/
    |   |   `-- Test-I2C-Uno2.ino
    |   |-- Test-Ultrasonic/
    |   |   `-- Test-Ultrasonic.ino
    |   |-- Test-Camera/
    |   |   `-- Test-Camera.ino
    |   `-- README.md
    |
    |-- Legacy-Code/
    |   |-- realtmieTestingNano.ino
    |   |-- realtmieTestingUno.ino
    |   |-- realtmieTestingNanoTarget.ino
    |   `-- realtmieTestingUnoTarget.ino
    |
    |-- docs/
    |   |-- HARDWARE-CONNECTIONS.md
    |   |-- HARDWARE-VERIFICATION.md
    |   |-- SYSTEM-ARCHITECTURE.md
    |   |-- COMMUNICATION-PROTOCOL.md
    |   |-- BLUETOOTH-PAIRING.md
    |   |-- LIBRARY-INSTALLATION.md
    |   |-- UPLOAD-GUIDE.md
    |   |-- USER-GUIDE.md
    |   |-- CALIBRATION-GUIDE.md
    |   |-- TESTING-GUIDE.md
    |   |-- TROUBLESHOOTING.md
    |   |-- SAFETY-GUIDE.md
    |   |-- LEGACY-CODE-CHANGES.md
    |   `-- BUILD-REPORT.md
    |
    |-- scripts/
    |   |-- build_web_assets.py
    |   |-- compile_all.ps1
    |   `-- README.md
    |
    |-- .gitignore
    |-- CHANGELOG.md
    `-- README.md

You may adjust internal module filenames when technically necessary, but preserve the five main firmware folder names and the Website folder.

Every Arduino sketch must be inside a folder with exactly the same name as its main .ino file.

Every firmware folder must be independently openable and compilable using Arduino IDE.

Do not require users to manually copy shared headers between folders.

Maintain consistency between communication protocol definitions.

Do not create unnecessary empty files.

---

## 13. Emergency Stop and Safety

Implement one system-wide emergency stop function.

It must:

- Stop all four DC motors.
- Stop incremental servo movement.
- Disable automatic driving.
- Disable automatic camera movement.
- Clear active commands.
- Block new movement commands.
- Remain latched until explicitly reset.

Arduino Uno 1 and Arduino Uno 2 must have their own local safety checks.

Do not depend entirely on the ESP32 to stop actuators.

If ESP32 heartbeats are lost, both Uno boards must enter a safe state.

If the ESP32 resets, the car must not restart movement automatically.

If a sensor becomes unreliable, stop the affected driving movement.

Do not allow unknown obstacle distances to be treated as a clear path.

Use safe startup and shutdown behavior.

Document that a software emergency stop is not a substitute for a physical power disconnect.

Keep a physical power disconnect accessible during testing.

---

## 14. Code Quality Requirements

Write clean, readable, maintainable code.

Requirements:

- Use meaningful variable names.
- Use simple English comments.
- Use functions and modules.
- Avoid unnecessary complexity.
- Use millis() for non-blocking timing.
- Avoid long delay() calls in runtime control loops.
- Use bounded communication and sensor timeouts.
- Avoid dynamic String allocation in frequently executed Arduino Uno code.
- Use fixed-size buffers where appropriate.
- Respect Arduino Uno SRAM limitations.
- Prevent integer overflow and invalid array access.
- Validate incoming commands.
- Keep interrupt callbacks short.
- Check timer and interrupt conflicts.
- Use configurable debug logging.
- Avoid excessive Serial output.
- Handle initialization failures safely.
- Avoid memory leaks.
- Keep hardware configuration values in Config.h files.
- Keep camera pin configuration separate.
- Do not hard-code secrets.
- Do not add unnecessary libraries.

Preserve useful functions and algorithms from my existing source code.

Do not modify working legacy behavior without documenting the reason.

---

## 15. Libraries and Development Environment

Target Arduino IDE 2.x on Windows.

Use Arduino CLI for automated compilation if it is available.

For Arduino Nano:

- Wire
- SoftwareSerial
- Adafruit MPU6050
- Adafruit Unified Sensor
- Any required dependency supported by the selected library version

For Arduino Uno 1:

- Wire
- SoftwareSerial
- AFMotor, compatible with Motor Shield V1

For Arduino Uno 2:

- Wire
- SoftwareSerial
- Arduino Servo library or another verified compatible implementation

For ESP32-S3:

- WiFi
- Wire
- ESP32 camera driver
- Compatible local web server implementation

Verify actual library compatibility before selecting dependencies.

Avoid mixing incompatible Arduino ESP32 Core APIs.

Document:

- Exact tested library versions
- Exact board package versions
- Arduino IDE board selections
- Arduino Nano processor selection
- Old bootloader option, if required
- ESP32 board selection
- USB upload settings
- Flash settings
- PSRAM settings
- Required board package installation instructions

Do not claim that a library or board configuration has been tested unless it has actually been tested.

---

## 16. README Documentation

Write all documentation in the simplest possible English.

Assume that the user is a beginner in embedded programming.

Avoid difficult technical vocabulary unless it is necessary.

The main README.md must include:

1. Project introduction.
2. Main features.
3. Hardware list.
4. System architecture.
5. Wiring tables.
6. Required libraries.
7. Code folder explanation.
8. Bluetooth pairing instructions.
9. How to upload each firmware.
10. How to connect to the website.
11. How to use Manual Mode.
12. How to use Automatic Mode.
13. How to use Web Mode.
14. How to change operating modes.
15. How to calibrate the motors and servos.
16. How to use Emergency Stop.
17. Hardware testing instructions.
18. Common problems and solutions.
19. Important safety instructions.
20. Known limitations.

Use short sentences, simple explanations, tables, and step-by-step instructions.

Provide Mermaid diagrams for system architecture, mode switching, and communication flow.

### Firmware Upload Table

Include a table showing exactly which code goes into which board:

| Board | Firmware Folder |
|---|---|
| Nano Driving | Arduino-Nano-MPU-Driver |
| Nano Servo Controller | Arduino-Nano-MPU-Target |
| Uno Driving | Arduino-Uno-4TTDC |
| Uno Servo Controller | Arduino-Uno-3Servo |
| ESP32-S3-CAM | ESP32-S3-CAM-MainController |

Explain that each firmware must be uploaded separately to its corresponding board.

---

## 17. Hardware Testing

Create independent hardware test sketches.

All test sketches must start in a safe state.

Motor and servo tests must require deliberate user activation.

Provide this recommended testing order:

1. Test the power supplies and common ground.
2. Test the four DC motors with the wheels lifted.
3. Test the three servos individually.
4. Test both MPU6050 modules.
5. Test both HC-05 Bluetooth pairs.
6. Test ESP32 Wi-Fi.
7. Test the I2C connection to Uno 1.
8. Test the I2C connection to Uno 2.
9. Test both Arduino Uno boards on the shared bus.
10. Test the front ultrasonic sensor.
11. Test the rear ultrasonic sensor.
12. Test the camera.
13. Test the website without movement.
14. Test Manual Mode.
15. Test Web Mode.
16. Test Automatic Mode at low speed.
17. Test emergency stop and connection failures.

For every test, document:

- Which sketch to upload.
- Which board to select.
- How to start the test.
- Expected result.
- How to identify failure.
- How to fix common problems.

Do not enable automatic movement until all required hardware checks pass.

---

## 18. Integration Testing and Acceptance Criteria

The project is complete only when the following requirements are implemented and their test status is documented:

### Manual Mode

- Both gesture controllers communicate independently.
- Car movement follows the driving gestures.
- Servo movement follows the second controller.
- Both systems can operate at the same time.
- Motors stop when driving Bluetooth commands are lost.
- Servo movement stops when servo Bluetooth commands are lost.

### Automatic Mode

- Both ultrasonic sensors provide valid distance readings.
- The car responds conservatively to obstacles.
- Missing sensor data causes a safe stop.
- The camera identifies a red paper marker.
- Camera-only demonstration features respect mechanical limits.
- Camera processing does not block driving safety.

### Web Mode

- The user can connect to the ESP32 access point.
- The website opens on mobile and desktop.
- Driving controls work correctly.
- Camera mount controls work correctly.
- The website displays sensor and connection status.
- Disconnecting the browser stops web-controlled movement.

### Mode Switching

- Only one operating mode controls actuators.
- Previous commands are cleared.
- Both Uno boards acknowledge the new mode.
- The system requires explicit enabling after mode changes.

### Failure Testing

Test or document how to test:

- Bluetooth disconnect
- Wi-Fi disconnect
- ESP32 restart
- Uno restart
- I2C communication failure
- Invalid Bluetooth message
- Invalid web command
- Missing ultrasonic reading
- Camera failure
- Emergency stop
- Rapid mode switching
- Power interruption

---

## 19. Build Verification

Inspect the repository before writing code.

Use the following implementation sequence:

Phase 1: Analyze and preserve legacy code.

Phase 2: Verify pin assignments and identify hardware blockers.

Phase 3: Implement Arduino Nano firmware.

Phase 4: Implement Arduino Uno firmware.

Phase 5: Implement and verify I2C communication.

Phase 6: Implement ESP32 mode management and ultrasonic sensing.

Phase 7: Implement automatic driving.

Phase 8: Implement camera functionality.

Phase 9: Implement the website.

Phase 10: Integrate safety features.

Phase 11: Compile and test all available firmware.

Phase 12: Write final documentation.

Do not stop after creating a plan. Implement the project.

If Arduino CLI is available, compile all five production firmware sketches and the hardware test sketches using the correct board targets.

Fix compilation errors.

Check website JavaScript and embedded asset generation.

Record flash and RAM usage where available.

Record actual compilation results in docs/BUILD-REPORT.md.

Use these verification statuses:

- COMPILE PASSED
- COMPILE FAILED
- NOT COMPILED
- HARDWARE TEST REQUIRED
- HARDWARE VERIFIED

Never fabricate compilation results or hardware test results.

Do not label the complete system ready for deployment if essential hardware configuration is missing.

Clearly distinguish code completion, successful compilation, and real hardware verification.

---

## 20. Final Deliverables

Deliver:

- Five complete production firmware projects.
- Complete responsive local website.
- ESP32 web server integration.
- Three-mode operating system.
- Shared I2C communication protocol.
- Safety and timeout features.
- Independent hardware test sketches.
- Complete original legacy code backup.
- Simple English README files.
- Wiring documentation.
- Upload instructions.
- Bluetooth pairing instructions.
- User operation guide.
- Calibration instructions.
- Troubleshooting guide.
- Build verification report.
- Change log.

Do not leave core features as pseudocode, empty functions, or undocumented TODO comments.

Only genuinely hardware-dependent settings may remain unconfigured, and they must be clearly documented.

When finished, provide a concise final summary containing:

1. What was implemented.
2. Which files were created.
3. Which legacy behaviors were preserved.
4. Which problems were fixed.
5. Which firmware compiled successfully.
6. Which hardware settings require verification.
7. Which code must be uploaded to each board.
8. How to open and use the website.
9. Remaining limitations.

Start by reading the four existing Arduino source files and inspecting the current repository.

Then implement the complete upgrade.



# ADDITIONAL PROMPT — VERIFIED ESP32-S3-CAM CONFIGURATION

## 1. Important Update

This section supplements the previous Smart Robotic Car Master Prompt.

If any previous camera configuration requirement conflicts with this section, follow this updated section.

I have already successfully tested my ESP32-S3-CAM with the OV3660 camera using my laptop.

The camera initializes correctly, connects to Wi-Fi, and provides live video through a web browser.

Therefore:

- Do not guess the camera pin mapping.
- Do not use a generic ESP32-CAM pin mapping.
- Do not use the AI-Thinker ESP32-CAM configuration.
- Do not replace my working camera configuration.
- Do not ask me to identify the camera pins again.
- Preserve the tested configuration as the starting point for integration.

The camera pin mapping is verified through my standalone camera test. The complete integrated robotic system still requires testing.

---

## 2. Verified Camera Pin Mapping

Use the following exact camera pin configuration.

Create or update `CameraPins.h` in the ESP32 production firmware folder.

```cpp
#ifndef CAMERA_PINS_H
#define CAMERA_PINS_H

// Verified ESP32-S3-CAM with OV3660

#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1

#define XCLK_GPIO_NUM     15

#define SIOD_GPIO_NUM     4
#define SIOC_GPIO_NUM     5

#define Y2_GPIO_NUM       11
#define Y3_GPIO_NUM       9
#define Y4_GPIO_NUM       8
#define Y5_GPIO_NUM       10
#define Y6_GPIO_NUM       12
#define Y7_GPIO_NUM       18
#define Y8_GPIO_NUM       17
#define Y9_GPIO_NUM       16

#define VSYNC_GPIO_NUM    6
#define HREF_GPIO_NUM     7
#define PCLK_GPIO_NUM     13

#endif
```

These camera GPIO assignments must not be changed without a documented hardware reason.

---

## 3. Complete ESP32 GPIO Configuration

Use the following complete GPIO allocation.

| Function | GPIO |
|---|---:|
| Camera XCLK | 15 |
| Camera SIOD | 4 |
| Camera SIOC | 5 |
| Camera D0 / Y2 | 11 |
| Camera D1 / Y3 | 9 |
| Camera D2 / Y4 | 8 |
| Camera D3 / Y5 | 10 |
| Camera D4 / Y6 | 12 |
| Camera D5 / Y7 | 18 |
| Camera D6 / Y8 | 17 |
| Camera D7 / Y9 | 16 |
| Camera VSYNC | 6 |
| Camera HREF | 7 |
| Camera PCLK | 13 |
| Uno 1 motor I2C SDA | 1 |
| Uno 1 motor I2C SCL | 41 |
| Uno 2 servo I2C SDA | 38 |
| Uno 2 servo I2C SCL | 39 |
| Front Ultrasonic TRIG | 42 |
| Front Ultrasonic ECHO | 47 |
| Rear Ultrasonic TRIG | 21 |
| Rear Ultrasonic ECHO | 14 |

Camera PWDN and RESET are not connected and must remain defined as -1.

There are no duplicate GPIO assignments between the provided camera configuration and the external peripheral configuration.

Keep all peripheral settings in `Config.h`.

```cpp
#define UNO_DRIVER_I2C_SDA    1
#define UNO_DRIVER_I2C_SCL    41
#define UNO_SERVO_I2C_SDA     38
#define UNO_SERVO_I2C_SCL     39

#define FRONT_TRIG_PIN        42
#define FRONT_ECHO_PIN        47

#define REAR_TRIG_PIN         21
#define REAR_ECHO_PIN         14

#define UNO_DRIVER_ADDRESS    0x08
#define UNO_SERVO_ADDRESS     0x09

#define I2C_CLOCK_HZ          10000
```

Do not silently change these connections.

Add a GPIO allocation table to `docs/HARDWARE-CONNECTIONS.md`.

---

## 4. Existing Working Camera Project

My standalone camera test project contains the following files:

- Main camera sketch (.ino)
- `camera_pins.h`
- `board_config.h`
- `app_httpd.cpp`
- `camera_index.h`

The existing `board_config.h` includes `camera_pins.h`.

The existing camera sketch uses:

- Arduino.h
- esp_camera.h
- WiFi.h
- board_config.h
- startCameraServer()
- setupLedFlash(), conditionally when an LED pin is configured

The existing project uses the ESP32 camera web server implementation.

Locate and inspect these files if they are available in the repository.

Preserve the complete original camera project inside:

`Legacy-Code/ESP32-S3-CAM-Original/`

Do not overwrite the original working camera test.

If some original files are missing, document which files are unavailable. Do not pretend that they were inspected.

Use the compatible official Espressif CameraWebServer implementation as a reference when necessary.

---

## 5. Verified Camera Initialization Settings

My existing camera code successfully uses the following settings.

| Setting | Value |
|---|---|
| Camera sensor | OV3660 |
| XCLK frequency | 20 MHz |
| LEDC channel | LEDC_CHANNEL_0 |
| LEDC timer | LEDC_TIMER_0 |
| Initial pixel format | PIXFORMAT_JPEG |
| Initial frame size | FRAMESIZE_UXGA |
| Streaming frame size | FRAMESIZE_QVGA |
| Default JPEG quality | 12 |
| Default frame buffer count | 1 |
| Default grab mode | CAMERA_GRAB_WHEN_EMPTY |
| Default frame buffer location | CAMERA_FB_IN_PSRAM |
| Serial baud rate | 115200 |

When PSRAM is available:

- JPEG quality = 10
- Frame buffer count = 2
- Grab mode = CAMERA_GRAB_LATEST

When PSRAM is unavailable:

- Initial frame size = FRAMESIZE_SVGA
- Frame buffer location = CAMERA_FB_IN_DRAM

After successful camera initialization, the original code changes the streaming frame size to FRAMESIZE_QVGA.

Preserve this tested behavior as the initial camera baseline.

Initialize camera configuration structures safely, including all fields required by the installed camera driver version.

Check whether `jpeg_buffer_size` and other version-dependent fields exist in the selected ESP32 Arduino Core.

Do not introduce compilation errors by using unsupported camera configuration fields.

---

## 6. OV3660 Sensor Settings

The original working code applies these corrections when the detected camera sensor is OV3660:

```cpp
sensor_t *s = esp_camera_sensor_get();

if (s != nullptr && s->id.PID == OV3660_PID) {
    s->set_vflip(s, 1);
    s->set_brightness(s, 1);
    s->set_saturation(s, -2);
}
```

The original code then uses:

```cpp
s->set_framesize(s, FRAMESIZE_QVGA);
```

Preserve these sensor corrections initially.

Make camera brightness, saturation, orientation, resolution, and JPEG quality configurable.

Do not unnecessarily change image orientation or image quality.

Document any later changes and explain why they are required.

---

## 7. Camera and External I2C Compatibility

The camera uses SCCB communication through:

- SIOD = GPIO4
- SIOC = GPIO5

The two Arduino Uno boards use a separate external I2C connection:

- SDA = GPIO1
- SCL = GPIO41

Even though the GPIO pins do not overlap, camera SCCB and external I2C may compete for the ESP32 hardware I2C controllers.

This must be checked carefully.

Requirements:

- Inspect the camera driver's SCCB implementation.
- Identify which hardware I2C controller the camera uses.
- Use an available separate I2C controller for communication with the two Arduino Uno boards.
- Use Wire or Wire1 according to the verified controller allocation.
- Do not assume Wire or Wire1 is always available.
- Do not initialize the same I2C controller twice with different pins.
- Do not accidentally disconnect the camera SCCB bus.
- Verify initialization order.
- Verify both Uno addresses while the camera is streaming.
- Check I2C communication while ultrasonic sensing is active.

Create a dedicated integration test for simultaneous camera and external I2C operation.

Document the final I2C controller allocation in HARDWARE-VERIFICATION.md.

---

## 8. Integrate the Existing Camera Web Server

The existing camera project already has a working web server.

Reuse suitable components from `app_httpd.cpp` instead of unnecessarily rewriting the entire camera streaming implementation.

Preserve:

- Camera initialization
- JPEG image capture
- MJPEG streaming
- HTTP response handling
- Camera frame buffer management
- Camera error handling

Inspect all existing HTTP endpoints and server ports.

Avoid:

- Duplicate HTTP servers binding to the same port
- Duplicate route handlers
- Duplicate startCameraServer() definitions
- Duplicate camera initialization
- Multiple tasks accessing camera buffers without coordination
- Blocking the main robotic control loop

The final production website must combine the camera preview and robotic vehicle controls into a single dashboard.

The old camera-only interface must remain available in the standalone legacy project.

---

## 9. Live Camera Feed

The camera feed must be available in all three operating modes:

- Manual Gesture Mode
- Automatic Mode
- Web Control Mode

Changing operating modes must not unnecessarily restart the camera.

The website must provide:

- Live camera preview
- Start stream button
- Stop stream button
- Full-screen preview
- Camera connection status
- Camera error message
- Automatic stream reconnection where appropriate

Use the existing working MJPEG streaming implementation if it is compatible with the final architecture.

Keep QVGA resolution as the initial production streaming default.

Allow resolution and JPEG quality adjustments if they do not interfere with reliable control.

The camera stream must not block:

- I2C communication
- Ultrasonic sensor measurements
- Motor stop commands
- Mode switching
- Heartbeat processing
- Emergency stop

---

## 10. Camera Image Processing

Preserve the existing JPEG streaming configuration.

For the educational red paper recognition demonstration:

- Provide passive red paper detection in the camera image.
- Display whether a red paper marker is visible.
- Display the recognition result on the website.
- Clearly label the recognition feature as color-based image processing.
- Handle missing or invalid camera frames safely.

Any image processing must use a separate camera-only demonstration setup with no laser or hazardous emitter attached.

Do not implement automated laser pointing, laser activation, or a detection-to-laser-control pipeline.

Do not introduce unnecessary AI models, cloud APIs, or external image processing services.

Ensure image processing cannot interfere with critical robotic vehicle safety operations.

---

## 11. Camera Resource Management

Use a single coordinated camera management subsystem.

Requirements:

- Initialize the camera only when necessary.
- Check camera initialization results.
- Handle null frame buffers.
- Return acquired camera frame buffers correctly.
- Prevent double-return and use-after-return errors.
- Avoid unnecessary memory allocations.
- Monitor available memory and PSRAM.
- Avoid camera resource conflicts between streaming and passive image processing.
- Avoid blocking safety-critical tasks.
- Recover gracefully from camera errors.

Do not change camera pixel formats or reinitialize the camera repeatedly during normal operation without a justified technical reason.

When camera initialization fails:

- Show CAMERA ERROR on the dashboard.
- Disable camera-dependent features.
- Preserve independent safety monitoring.
- Keep actuators stopped until their own startup checks and explicit enabling are complete.

---

## 12. Update Wi-Fi Configuration

My existing camera test uses Wi-Fi Station Mode to connect to a Wi-Fi router.

Preserve the ability to use Station Mode.

However, the final robotic system must support two network configurations.

### Option A — Access Point Mode

This is the default production configuration.

- ESP32 creates its own Wi-Fi network.
- Phone or laptop connects directly to the ESP32.
- Internet access is not required.
- The website is hosted locally on ESP32.
- Default SSID: Smart-Robot-Car
- Default expected IP: 192.168.4.1
- Password must be configurable.

### Option B — Station Mode

- ESP32 connects to an existing Wi-Fi router.
- Phone or laptop connects to the same network.
- The Serial Monitor displays the ESP32 IP address.
- The user opens that IP address in a browser.

Use a configurable network mode.

Do not copy my previous Wi-Fi password into the public source code.

Create:

- `WiFiConfig.h`
- `WiFiSecrets.example.h`
- A local secrets configuration excluded through `.gitignore`, if required

Do not use an infinite blocking Wi-Fi connection loop.

Handle connection failure and reconnection safely.

Print the current network mode and actual IP address to the Serial Monitor.

---

## 13. Updated ESP32 Folder Structure

Update the existing proposed ESP32 firmware folder as follows:

    ESP32-S3-CAM-MainController/
    |
    |-- ESP32-S3-CAM-MainController.ino
    |-- Config.h
    |-- CameraPins.h
    |-- WiFiConfig.h
    |-- WiFiSecrets.example.h
    |
    |-- CameraManager.h
    |-- CameraManager.cpp
    |
    |-- CameraStream.h
    |-- CameraStream.cpp
    |
    |-- RedMarkerDetection.h
    |-- RedMarkerDetection.cpp
    |
    |-- ModeManager.h
    |-- ModeManager.cpp
    |
    |-- I2CManager.h
    |-- I2CManager.cpp
    |
    |-- UltrasonicSensors.h
    |-- UltrasonicSensors.cpp
    |
    |-- AutoDriving.h
    |-- AutoDriving.cpp
    |
    |-- WebServerManager.h
    |-- WebServerManager.cpp
    |
    |-- Protocol.h
    |-- WebAssets.h
    `-- README.md

If the existing `app_httpd.cpp` is reused directly, organize it consistently with CameraStream and WebServerManager.

Do not duplicate the same streaming logic across multiple files.

Every file must have a clear purpose.

Keep the entire ESP32 firmware directly compilable in Arduino IDE.

---

## 14. Preserve Original Camera Test

Create the following legacy project folder:

    Legacy-Code/
    `-- ESP32-S3-CAM-Original/
        |-- ESP32-S3-CAM-Original.ino
        |-- camera_pins.h
        |-- board_config.h
        |-- app_httpd.cpp
        |-- camera_index.h
        `-- README.md

Preserve the original tested source files if available, except for removing exposed credentials from repository-tracked copies.

Clearly document any filename changes required by Arduino IDE.

Do not modify the user's original source files.

Also create a standalone camera test using the verified pin mapping:

    Hardware-Tests/
    |-- Test-Camera/
    |-- Test-Camera-I2C/
    |-- Test-Camera-Ultrasonic/
    `-- Test-ESP32-FullIntegration/

Each test must include a valid Arduino sketch and simple English instructions.

All integration tests must keep physical movement disabled unless explicitly required and safely enabled.

---

## 15. Camera Integration Testing Order

Perform or provide instructions for the following tests:

### Test 1 — Camera Only

- Initialize the OV3660 camera.
- Connect to Wi-Fi.
- Open the browser.
- Verify live video.

### Test 2 — Camera and I2C

- Initialize the camera.
- Initialize the external I2C controller.
- Detect Arduino Uno 1 at address 0x08.
- Detect Arduino Uno 2 at address 0x09.
- Verify communication while the camera is streaming.

### Test 3 — Camera and Ultrasonic Sensors

- Start the camera stream.
- Read the front ultrasonic sensor.
- Read the rear ultrasonic sensor.
- Verify stable sensor readings.
- Check for camera interruptions.

### Test 4 — Camera and Website

- Open the final robotic dashboard.
- Verify live camera preview.
- Verify sensor status.
- Verify network status.
- Verify mode selection with movement disabled.

### Test 5 — Full System Integration

- Verify camera streaming.
- Verify both Arduino Uno connections.
- Verify both ultrasonic sensors.
- Verify communication heartbeats.
- Verify emergency stop.
- Verify safe mode switching.
- Verify connection-loss behavior.

Only after these tests pass should supervised movement testing begin.

---

## 16. Update Hardware Verification Status

Update `docs/HARDWARE-VERIFICATION.md` with the following status:

| Component | Status |
|---|---|
| OV3660 camera pin mapping | USER VERIFIED |
| Standalone camera initialization | USER VERIFIED |
| Standalone Wi-Fi camera streaming | USER VERIFIED |
| Camera GPIO allocation | PROVIDED AND VERIFIED BY USER |
| External peripheral GPIO allocation | PROVIDED BY USER |
| Duplicate GPIO check | PASSED FOR PROVIDED MAPPING |
| Camera SCCB and external I2C coexistence | INTEGRATION TEST REQUIRED |
| Camera and ultrasonic coexistence | INTEGRATION TEST REQUIRED |
| Camera and final website integration | TEST REQUIRED |
| Full system operation | HARDWARE TEST REQUIRED |

Do not incorrectly label the camera pin mapping as unknown.

Do not claim that the integrated firmware has already been tested.

---

## 17. Documentation Requirements

Update the main README and ESP32 README.

Use the simplest possible English.

Explain:

- Which camera model is used.
- Which GPIO pins are assigned to the camera.
- Which GPIO pins are assigned to the external components.
- How to install the required ESP32 board package.
- How to select the correct ESP32-S3 board.
- How to configure PSRAM.
- How to upload the ESP32 firmware.
- How to connect to the ESP32 Wi-Fi network.
- How to open the website.
- How to start and stop the camera stream.
- How to troubleshoot camera initialization errors.
- How to troubleshoot I2C and camera resource conflicts.

Use the ESP32 Arduino Core version and board settings from my successful standalone camera test when available.

If those settings are unavailable, clearly document the proposed settings and their unverified status.

---

## 18. Final Instruction

Continue implementing the complete project described in the original Master Prompt.

Use my verified camera pin mapping and working camera initialization configuration.

Do not recreate working camera functionality unnecessarily.

Preserve the original camera test project.

Integrate the live camera feed into the final website.

Keep the existing physical connections unchanged unless an actual hardware conflict is identified.

Complete all independent firmware, website, and documentation requirements.

Compile the final sketches where possible.

Record real compilation results and remaining hardware verification requirements.

Do not stop after providing a plan or sample code. Create the actual project files.
