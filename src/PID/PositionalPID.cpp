#include "PositionalPID.h"

#define PID_DEBUG

PositionalPID::PositionalPID(float kp, float ki, float kd) 
    : PIDController(kp, ki, kd) {
}

void PositionalPID::setParameters(float kp, float ki, float kd) {
    this->Kp = kp;
    this->Ki = ki;
    this->Kd = kd;
}

void PositionalPID::setTarget(float target) {
    this->target = target;
}

float PositionalPID::getOutput() const {
    return output;
}

void PositionalPID::calculate(float currentPosition, float dt) {
    // Calculate error
    float error = target - currentPosition;

    // Proportional term
    float p = error * Kp;

    // Integral term with anti-windup clamping
    this->integral += error * dt;
    this->integral = std::clamp(this->integral, -60.f, 60.f);
    float i = this->integral * Ki;
    
    // Derivative term
    float d = (error - prevError) * Kd;
    prevError = error;

    // Calculate the raw output
    this->output = p + i + d;

    // Clamp the final output (if applicable)
    this->output = std::clamp(this->output, -60.f, 60.f);

#ifdef PID_DEBUG
    Dp = p;
    Di = i;
    Dd = d;
#endif
}
