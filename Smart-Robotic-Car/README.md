# Smart Robotic Car

This is an indoor educational robot car. It has three modes:

1. **Manual Mode** - use two gesture controllers.
2. **Automatic Mode** - drive slowly and react to obstacles.
3. **Web Mode** - use a phone or computer to drive, move the camera, and watch live video.

## Safety first

- Lift the wheels off the floor during the first motor tests.
- Keep a physical power switch or battery connector near you.
- Do not connect a 5 V signal directly to an ESP32 pin.
- Use suitable external power for the motors and servos.
- Connect all board grounds together.
- Do not connect a laser or another dangerous emitter.
- Test each board separately before testing the complete car.

## Install the software

Install **Arduino IDE 2.x**.

Install these board packages:

- Arduino AVR Boards
- esp32 by Espressif Systems

Install these libraries with **Tools > Manage Libraries**:

- Adafruit MPU6050
- Adafruit Unified Sensor
- AFMotor library for the Adafruit Motor Shield V1

`Wire`, `SoftwareSerial`, `Servo`, `WiFi`, and `esp_camera` come with the board packages.

## Which file goes to which board?

Upload all five production files. Upload each file only to the board shown below.

| Board | Open this file in Arduino IDE | Board selection |
|---|---|---|
| Nano Driving Gesture Controller | `Arduino-Nano-MPU-Driver/Arduino-Nano-MPU-Driver.ino` | Arduino Nano |
| Nano Servo Gesture Controller | `Arduino-Nano-MPU-Target/Arduino-Nano-MPU-Target.ino` | Arduino Nano |
| Uno Motor Controller | `Arduino-Uno-4TTDC/Arduino-Uno-4TTDC.ino` | Arduino Uno |
| Uno Servo Controller | `Arduino-Uno-3Servo/Arduino-Uno-3Servo.ino` | Arduino Uno |
| Main ESP32 Controller | `ESP32-S3-CAM-MainController/ESP32-S3-CAM-MainController.ino` | Your exact ESP32-S3 board |

Do not upload files from `Legacy-Code`. They are backups only.

## Prepare Wi-Fi

Do this before uploading the ESP32 firmware:

1. Open `ESP32-S3-CAM-MainController`.
2. Copy `WiFiSecrets.example.h`.
3. Rename the copy to `WiFiSecrets.h`.
4. Open `WiFiSecrets.h`.
5. Change `WIFI_AP_PASSWORD` to your own password. Use at least 8 characters.
6. Save the file.

The default Wi-Fi name is `Smart-Robot-Car`.

## How to upload

Upload one board at a time. Disconnect motor and servo power while uploading.

### Upload the two Nano boards

1. Connect one Nano to the computer.
2. Open its file from the upload table.
3. Select **Tools > Board > Arduino AVR Boards > Arduino Nano**.
4. Select **ATmega328P**. Try **ATmega328P (Old Bootloader)** if upload fails.
5. Select the correct USB port.
6. Click **Upload**.
7. Disconnect it and repeat for the second Nano.

Keep the servo gesture Nano still for about two seconds every time it starts. It calibrates its MPU6050 during this time.

### Upload the two Uno boards

1. Connect one Uno to the computer.
2. Open its file from the upload table.
3. Select **Arduino Uno**.
4. Select the correct USB port.
5. Click **Upload**.
6. Disconnect it and repeat for the second Uno.

### Upload the ESP32-S3-CAM

1. Connect the ESP32-S3-CAM.
2. Open `ESP32-S3-CAM-MainController/ESP32-S3-CAM-MainController.ino`.
3. Select the exact ESP32-S3 board used by your camera.
4. Enable **PSRAM**.
5. Select the correct USB port.
6. Click **Upload**.
7. Open Serial Monitor at **115200 baud**.
8. Press the ESP32 reset button.
9. Check for `CAMERA READY` and the IP address.

The exact ESP32 menu settings depend on the board model. The original tested board configuration files were not included in this repository.

## How to run the system

1. Check all wires with `docs/HARDWARE-CONNECTIONS.md`.
2. Lift the wheels off the floor.
3. Check that all boards share a common ground.
4. Turn on the Arduino and ESP32 power.
5. Turn on motor and servo power.
6. Wait for the servo gesture Nano to finish calibration.
7. Connect a phone or computer to `Smart-Robot-Car`.
8. Enter the password from `WiFiSecrets.h`.
9. Open `http://192.168.4.1`.
10. Check the motor, servo, camera, and distance status.
11. Select a mode and press **Set mode**.
12. Press **Arm** only when the area is safe.

The system starts stopped and disarmed. It also stops and disarms after every mode change.

## How to use the modes

### Manual Mode

1. Select **Manual** and press **Set mode**.
2. Check that both Uno controllers are online.
3. Press **Arm**.
4. Tilt the driving controller to move the car.
5. Tilt the second controller to move the three-servo mechanism.
6. Return both controllers to neutral to stop.

If Bluetooth data stops, the Uno boards stop movement.

### Automatic Mode

1. Put the car in a clear indoor area.
2. Select **Automatic** and press **Set mode**.
3. Check that both distance values are valid.
4. Press **Arm**.
5. Watch the car and stay near the physical power switch.

Two ultrasonic sensors cannot see every side. This is not safe autonomous navigation.

### Web Mode

1. Select **Web** and press **Set mode**.
2. Press **Arm**.
3. Press and hold a direction button to move.
4. Release the button to stop.
5. Use the speed slider to change speed.
6. Use the pan and tilt buttons to move the camera.
7. Press **Start stream** to show live video.

| Key | Action |
|---|---|
| W or Up Arrow | Forward |
| S or Down Arrow | Backward |
| A or Left Arrow | Left |
| D or Right Arrow | Right |
| Space | Stop |

The car stops when the browser heartbeat is lost.

## Emergency Stop

Press the red **Emergency stop** button if anything moves incorrectly.

It stops the motors and servo mechanism, disables automatic driving, and blocks new movement. It stays active until you press **Reset stop**. After reset, the system returns to IDLE and remains disarmed.

## How to test

Test in this order. Do not continue when a test fails.

### Test 1: Power and wiring

Keep power off. Check common ground, power polarity, level converter wiring, and make sure no ESP32 input receives 5 V.

Expected result: no short circuit, hot wire, reversed power, or 5 V ESP32 input.

### Test 2: Four motors

Upload `Hardware-Tests/Test-4TTDC/Test-4TTDC.ino` to Uno 1.

1. Lift all wheels.
2. Open Serial Monitor at 9600 baud.
3. Send `ENABLE`.
4. Send `F`, `B`, `L`, `R`, and `S`.

Expected result: all wheels move correctly and `S` stops them. Change motor inversion in `Arduino-Uno-4TTDC/Config.h` if needed.

### Test 3: Three servos

Upload `Hardware-Tests/Test-3Servo/Test-3Servo.ino` to Uno 2.

1. Open Serial Monitor at 9600 baud.
2. Send `ENABLE`.
3. Send `1`, `2`, and `3`.

Expected result: only the selected servo makes a small movement and returns. Stop if a servo pushes against a mechanical limit.

### Test 4: MPU6050 sensors

Upload `Hardware-Tests/Test-MPU6050/Test-MPU6050.ino` to each Nano, one at a time.

Expected result: X, Y, and Z values change when the board is tilted. `MPU ERROR` must not appear.

### Test 5: HC-05 Bluetooth

Upload `Hardware-Tests/Test-HC05-Nano/Test-HC05-Nano.ino` to the driving Nano and `Hardware-Tests/Test-HC05-Uno/Test-HC05-Uno.ino` to the motor Uno.

Open both Serial Monitors at 9600 baud. The Nano sends `S0`, `F100`, `B120`, `L140`, and `R160` test messages. The Uno prints each received message and returns an `ACK` line to the Nano.

Expected result: text sent through one paired HC-05 appears at the other side.

### Test 6: I2C

Upload:

- Uno 1: `Hardware-Tests/Test-I2C-Uno1/Test-I2C-Uno1.ino`
- Uno 2: `Hardware-Tests/Test-I2C-Uno2/Test-I2C-Uno2.ino`
- ESP32: `Hardware-Tests/Test-I2C-Scanner/Test-I2C-Scanner.ino`

Expected result: the ESP32 finds address `0x08` and address `0x09`.

### Test 7: Ultrasonic sensors

Upload `Hardware-Tests/Test-Ultrasonic/Test-Ultrasonic.ino` to the ESP32. Put a flat object at a known distance from each sensor.

Expected result: front and rear values are close to the real distance. A missing echo must not mean that the path is clear.

### Test 8: Camera

Upload `Hardware-Tests/Test-Camera/Test-Camera.ino` to the ESP32.

Expected result: Serial Monitor shows `CAMERA READY` and changing JPEG byte sizes.

### Test 9: ESP32 integration

Upload and run these tests in order:

1. `Hardware-Tests/Test-Camera-I2C/Test-Camera-I2C.ino`
2. `Hardware-Tests/Test-Camera-Ultrasonic/Test-Camera-Ultrasonic.ino`
3. `Hardware-Tests/Test-ESP32-FullIntegration/Test-ESP32-FullIntegration.ino`

These tests do not send movement commands.

Expected result: camera, I2C, and sensors work without resets or missing data.

### Test 10: Complete system

1. Upload all five production files again.
2. Keep the wheels lifted.
3. Open the web page and check status while disarmed.
4. Test Manual Mode.
5. Test Web Mode.
6. Test Automatic Mode last and at low speed.
7. Disconnect Bluetooth during movement. Movement must stop.
8. Close the browser during Web movement. The motors must stop.
9. Disconnect an ultrasonic sensor in Automatic Mode. The motors must stop.
10. Press Emergency Stop in every mode. All movement must stop.
11. Restart the ESP32. The car must not move by itself.

Put the wheels on the floor only after all lifted-wheel tests pass.

## Project folders

| Folder | Purpose |
|---|---|
| `Arduino-Nano-MPU-Driver` | Driving gesture firmware |
| `Arduino-Nano-MPU-Target` | Camera gesture firmware |
| `Arduino-Uno-4TTDC` | Motor controller firmware |
| `Arduino-Uno-3Servo` | Servo controller firmware |
| `ESP32-S3-CAM-MainController` | Main controller and web server |
| `Website` | Editable web page files |
| `Hardware-Tests` | Test sketches |
| `Legacy-Code` | Original backups; do not use for normal upload |
| `docs` | Detailed guides |

## More help

- Wiring: `docs/HARDWARE-CONNECTIONS.md`
- Libraries: `docs/LIBRARY-INSTALLATION.md`
- Calibration: `docs/CALIBRATION-GUIDE.md`
- Testing: `docs/TESTING-GUIDE.md`
- Problems: `docs/TROUBLESHOOTING.md`
- Build status: `docs/BUILD-REPORT.md`

The firmware was not compiled on this computer because Arduino CLI is not installed. The complete system still needs real hardware testing.
