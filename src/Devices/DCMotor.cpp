#include "DCMotor.h"
#include "Arduino.h"

DCMotor::DCMotor(uint8_t motorA_pin, uint8_t motorB_pin, uint8_t motorPWM_pin) 
    : motorA_pin(motorA_pin), motorB_pin(motorB_pin), motorPWM_pin(motorPWM_pin) {}

void DCMotor::initialize() {
    pinMode(motorA_pin, OUTPUT);
    pinMode(motorB_pin, OUTPUT);
    pinMode(motorPWM_pin, OUTPUT);

    analogWriteFrequency(20000);
}

void DCMotor::setTargetPower(int power) {
    this->targetPWM = power;
}

float DCMotor::getCurrentPower() {
    return this->currentPWM;
}


void DCMotor::update(float dt) {
    // Gradually increase output PWM toward target PWM
    if (this->currentPWM < this->targetPWM) {
        // Increment current PWM by softStartRate, scaled by the elapsed time dt
        this->currentPWM += this->SoftStartRate * (dt / 1000.f);
        if (this->currentPWM > this->targetPWM) {
            this->currentPWM = this->targetPWM;  // Ensure we don’t overshoot
        }
    } else if (currentPWM > targetPWM) {
        // If decreasing, reduce the PWM
        this->currentPWM -= SoftStartRate * (dt / 1000.f);   
        if (this->currentPWM < this->targetPWM) {
            this->currentPWM = this->targetPWM;  // Ensure we don’t overshoot
        }
    }

    // Apply the current PWM to the motor control output
    applyPower(currentPWM);
}

void DCMotor::applyPower(int power) {
    if (power > 0) {
        digitalWrite(motorA_pin, HIGH);
        digitalWrite(motorB_pin, LOW);
    } else if (power < 0) {
        digitalWrite(motorA_pin, LOW);
        digitalWrite(motorB_pin, HIGH);
    } else {
        digitalWrite(motorA_pin, LOW);
        digitalWrite(motorB_pin, LOW);
    }

    analogWrite(motorPWM_pin, abs(power));
}
