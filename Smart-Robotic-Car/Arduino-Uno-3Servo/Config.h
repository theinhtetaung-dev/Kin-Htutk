#pragma once
constexpr uint8_t I2C_ADDRESS = 0x09;
constexpr uint8_t SERVO_1_PIN = 9, SERVO_2_PIN = 10, SERVO_3_PIN = 11;
constexpr int SERVO_1_MIN = 0, SERVO_1_MAX = 60;
constexpr int SERVO_2_MIN = 0, SERVO_2_MAX = 180;
constexpr int SERVO_3_MIN = 0, SERVO_3_MAX = 180;
constexpr int PAN_MIN = 0, PAN_MAX = SERVO_1_MAX + SERVO_2_MAX, PAN_HOME = 0;
constexpr int TILT_MIN = SERVO_3_MIN, TILT_MAX = SERVO_3_MAX, TILT_HOME = 0;
constexpr int SERVO_MIN_US = 1000, SERVO_MAX_US = 2000;
constexpr bool SERVO_1_INVERTED = false, SERVO_2_INVERTED = false,
               SERVO_3_INVERTED = false;
constexpr unsigned long SERVO_STEP_MS = 20, BLUETOOTH_TIMEOUT_MS = 200,
                        CONTROLLER_TIMEOUT_MS = 600;
constexpr unsigned long AUTO_TARGET_MIN_MS = 400, AUTO_TARGET_MAX_MS = 1200;
constexpr int AUTO_PAN_CHANGE = 45, AUTO_TILT_CHANGE = 30;
