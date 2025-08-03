#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>



// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C
#define SDA_PIN PA11
#define SCL_PIN PA10

// Motor X-axis
#define PIN_MOTOR_1A PA2
#define PIN_MOTOR_1B PA3
#define PIN_MOTOR_PWM_1 PB0

// Motor Y-axis
#define PIN_MOTOR_2A PA0
#define PIN_MOTOR_2B PA1
#define PIN_MOTOR_PWM_2 PA7

// Encoder X-axis
#define PIN_ENCODER_1A PB12
#define PIN_ENCODER_1B PB13

// Encoder Y-axis
#define PIN_ENCODER_2A PB14
#define PIN_ENCODER_2B PB15

// <Misc>
#define PIN_BUZZER PA6
#define PIN_CURRENT_SENSOR PA5

#endif