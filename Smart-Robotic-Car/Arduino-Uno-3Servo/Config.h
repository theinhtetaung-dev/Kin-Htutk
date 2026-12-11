#pragma once
constexpr uint8_t I2C_ADDRESS = 0x09;
constexpr uint8_t SERVO_1_PIN = 9, SERVO_2_PIN = 10, SERVO_3_PIN = 11;
constexpr int PAN_MIN = 10, PAN_MAX = 350, PAN_HOME = 180;
constexpr int TILT_MIN = 15, TILT_MAX = 165, TILT_HOME = 90;
constexpr int SERVO_MIN_US = 1000, SERVO_MAX_US = 2000;
constexpr bool SERVO_1_INVERTED = false, SERVO_2_INVERTED = false,
               SERVO_3_INVERTED = false;
constexpr unsigned long SERVO_STEP_MS = 20, BLUETOOTH_TIMEOUT_MS = 200,
                        CONTROLLER_TIMEOUT_MS = 600;
