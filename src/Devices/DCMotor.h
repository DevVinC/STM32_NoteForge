#pragma once

#include <Arduino.h>

class DCMotor {
public:
    bool EnableSoftStart = 0;
    float SoftStartRate = 300.f;

    DCMotor() = default;

    DCMotor(uint8_t motorA_pin, uint8_t motorB_pin, uint8_t motorPWM_pin);

    void initialize();

    void setTargetPower(int power);

    float getCurrentPower();

    void update(float dt);

private:
    uint8_t motorA_pin = 0;
    uint8_t motorB_pin = 0;
    uint8_t motorPWM_pin = 0;

    float currentPWM = 0;
    float targetPWM = 0;

    void applyPower(int power);
};