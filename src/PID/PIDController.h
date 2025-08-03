#pragma once

class PIDController {
public:
    float Kp = 0;
    float Ki = 0;
    float Kd = 0;

#ifdef PID_DEBUG
    float Dp = 0;
    float Di = 0;
    float Dd = 0;
#endif

    PIDController() = default;

    PIDController(float kp, float ki, float kd) 
        : Kp(kp), Ki(ki), Kd(kd) {
    }

    void setParameters(float kp, float ki, float kd) {
        this->Kp = kp;
        this->Ki = ki;
        this->Kd = kd;
    }
};