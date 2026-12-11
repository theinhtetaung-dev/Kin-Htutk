#pragma once
#include <stdint.h>
#define UNO_DRIVER_I2C_SDA 1
#define UNO_DRIVER_I2C_SCL 41
#define UNO_SERVO_I2C_SDA 38
#define UNO_SERVO_I2C_SCL 39
#define FRONT_TRIG_PIN 42
#define FRONT_ECHO_PIN 47
#define REAR_TRIG_PIN 21
#define REAR_ECHO_PIN 14
#define UNO_DRIVER_ADDRESS 0x08
#define UNO_SERVO_ADDRESS 0x09
#define I2C_CLOCK_HZ 10000
constexpr unsigned long HEARTBEAT_INTERVAL_MS = 200;
constexpr unsigned long WEB_TIMEOUT_MS = 700;
constexpr float AUTO_STOP_DISTANCE_CM = 10.0F;
constexpr float AUTO_SLOWDOWN_DISTANCE_CM = 40.0F;
constexpr uint8_t AUTO_CRUISE_SPEED = 120;
constexpr uint8_t AUTO_TURN_SPEED = 100;
constexpr uint8_t AUTO_ACCELERATION_STEP = 6;
constexpr unsigned long AUTO_COMMAND_INTERVAL_MS = 50;
constexpr unsigned long AUTO_DIRECTION_PAUSE_MS = 300;
constexpr float AUTO_REVERSE_CLEARANCE_CM = 40.0F;
constexpr unsigned long AUTO_REVERSE_MAX_DURATION_MS = 8000;
constexpr unsigned long AUTO_FORWARD_MIN_DURATION_MS = 1500;
constexpr unsigned long AUTO_FORWARD_MAX_DURATION_MS = 4500;
constexpr unsigned long AUTO_TURN_MIN_DURATION_MS = 300;
constexpr unsigned long AUTO_TURN_MAX_DURATION_MS = 1100;
