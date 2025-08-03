#pragma once

#include <Arduino.h>
#include "PIDController.h"
#include "Helpers.h"

#define PID_DEBUG

class PositionalPID : public PIDController{
public:
#ifdef PID_DEBUG
    float Dp = 0.f;
    float Di = 0.f;
    float Dd = 0.f;
#endif

    PositionalPID() = default;

    PositionalPID(float kp, float ki, float kd);

    void setParameters(float kp, float ki, float kd);
    void setTarget(float target);
    float getOutput() const;

    void calculate(float currentPosition, float dt);

private:
    float target = 0.f;
    float output = 0.f;
    float integral = 0.f;
    float prevError = 0.f;
};