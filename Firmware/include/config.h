#pragma once
#include <Arduino.h>

#define MPU_ADDR 0x68
#define BMP_ADDR 0x76

#define SDA D4
#define SCL D5
#define V_DIVIDER D0

#define MOTOR_1_FL D7
#define MOTOR_2_FR D8
#define MOTOR_3_RL D9
#define MOTOR_4_RR D10

#define FLIGHT_LOOP_US 2000
#define BARO_LOOP_US 20000
#define STATUS_LOOP_US 100000

#define PWM_FREQ 20000
#define PWM_RESOLUTION 10
#define PWM_MAX 1023

constexpr float PID_KP = 1.0f;
constexpr float PID_KI = 0.1f;      //Tuning will be done once parts are at hand
constexpr float PID_KD = 2.0f;