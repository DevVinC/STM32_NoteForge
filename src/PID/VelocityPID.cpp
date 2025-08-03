#include "VelocityPID.h"

#define PID_DEBUG

VelocityPID::VelocityPID(float kp, float ki, float kd) 
    : PIDController(kp, ki, kd) { }

void VelocityPID::setTarget(float target) {
    // detect direction changes
    if (target * this->prevTarget < 0.f) {
        this->reset();
        Serial.println("Direction changed!");
    }
    this->prevTarget = target;
    this->target = target;
}

float VelocityPID::getOutput() const {
    float finalOut = 0.f;

    if (this->output > this->Deadband) {
        finalOut = this->MinPWM + (this->output - this->Deadband);
    }

    // // Ensure output is at least minPWM if non-zero to overcome friction
    // if (this->output > Deadband && this->output <= this->MinPWM) {
    //     finalOut = this->MinPWM;
    // }
    // else finalOut = this->output;

    // Apply direction based on target velocity
    return this->target >= 0 ? finalOut : -finalOut;
}

void VelocityPID::calculate(float input, unsigned long dt) {
    // if (isnan(this->integral)) {
    //     Serial.println("Integral is NaN! Resetting to 0.");
    //     this->integral = 0.0f;
    // }

    // if (isnan(this->output)) {
    //     Serial.println("Output is NaN! Resetting to 0.");
    //     this->output = 0.0f;
    // }

    // // Apply low-pass filter to velocity reading
    this->filteredVelocity = Alpha * fabs(input) + (1.0f - Alpha) * this->filteredVelocity;

    // - Get error
    float error = fabs(target) - fabs(input);

    // 1. [Proportional]
    float p = this->Kp * (error - this->prevError);

    Serial.print(">PPPP:");
    Serial.println(p);

    // 2. [Integral]
    this->integral = error * dt;
    this->integral = std::clamp(this->integral, -fMAX_PWM, fMAX_PWM);
    float i = this->Ki * this->integral;

    // 3. [Derivative]
    float d = this->Kd * ((error - 2 * this->prevError + this->prevPrevError) / (float)dt);

    // - Compute change
    float deltaOut = p + i + d;

    // - Apply change
    this->output += deltaOut;

    this->output = std::clamp(this->output, 0.f, fMAX_PWM - this->MinPWM + this->Deadband);

    // Update stored errors for the next iteration
    this->prevPrevError = this->prevError;
    this->prevError = error;

#ifdef PID_DEBUG
    Dp = p;
    Di = i;
    Dd = d;
#endif
}

void VelocityPID::reset() {
    this->prevError = 0.f;
    this->prevPrevError = 0.f;
    this->integral = 0.f;
    this->output = 0.f;
    this->filteredVelocity = 0.f;
}
