#pragma once

#include <Arduino.h>
#include "PIDController.h"
#include "Constants.h"
#include "Helpers.h"
#include <math.h>

#define PID_DEBUG

class VelocityPID : public PIDController {
public:
    float MinPWM = 140.f;
    float Deadband = 20.f;
    float Alpha = 0.2f;

#ifdef PID_DEBUG
    float Dp = 0.f;
    float Di = 0.f;
    float Dd = 0.f;
#endif

    VelocityPID() = default;

    VelocityPID(float kp, float ki, float kd);

    void setTarget(float target);
    float getOutput() const;

    void calculate(float input, unsigned long dt);

    void reset();

    float output = 0.f;
private:
    float prevTarget = 0.f;
    float prevError = 0.f;
    float prevPrevError = 0.f;
    float integral = 0.f;
    float target = 0.f;
    float filteredVelocity = 0.01f;
};