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
constexpr float OBSTACLE_DISTANCE_CM = 30.0F;
constexpr float CLEAR_DISTANCE_CM = 40.0F;
constexpr uint8_t AUTO_SPEED = 120;
