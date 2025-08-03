
#include "SingleAxisController.h"

SingleAxisController::SingleAxisController(
    const DCMotor& motorConfig, 
    const Encoder& encoderConfig, 
    const PositionalPID& positionalPidConfig,
    const VelocityPID& velocityPidConfig,
    const PositionVerifier& verifierConfig
) {
    motor = motorConfig;
    encoder = encoderConfig;
    positionalPid = positionalPidConfig;
    velocityPid = velocityPidConfig;
    verifier = verifierConfig;
}

void SingleAxisController::initialize() {
    motor.initialize();
    motor.EnableSoftStart = true;
    motor.SoftStartRate = 3000.f;

    velocityPid.MinPWM = 140.f;
    velocityPid.Deadband = 20.f;

    encoder.initialize();
}

void SingleAxisController::setTargetPosition(long position) {
    if (controlMode == POS_CTRL_MODE) {
        this->lastTargetPosition = position;
        this->verifier.startVerification(position);
        this->positionalPid.setTarget(position);
    }

    Serial.println(lastTargetPosition);

}

void SingleAxisController::setTargetVelocity(double velocity) {
    if (controlMode == VEL_CTRL_MODE) {
        this->lastTargetVelocity = velocity;
    }
}

long SingleAxisController::getTargetPosition() {
    return this->lastTargetPosition;
}

long SingleAxisController::getPosition() {
    return this->currentPosition;
}

double SingleAxisController::getVelocity() {
    return this->currentVelocity;
}

double SingleAxisController::getTargetVelocity() {
    return this->lastTargetVelocity;
}

void SingleAxisController::freeze(bool state) {
    this->active = state;
}

void SingleAxisController::update(unsigned long deltaTime) {
    // Compute encoder velocity
    this->encoder.update(deltaTime);

    if (!active) {
        return;
    }

    // Read sensor values
    this->currentPosition = this->encoder.getPosition();
    this->currentVelocity = this->encoder.getVelocity();

    // Compute target velocity if Position Control
    if (controlMode == POS_CTRL_MODE) {
        positionalPid.calculate(currentPosition, deltaTime);
        this->lastTargetVelocity = positionalPid.getOutput();
    }

    // Compute target power (PWM)
    velocityPid.setTarget(this->lastTargetVelocity);
    velocityPid.calculate(currentVelocity, deltaTime);

    // Serial.println(deltaTime); 

    // Apply power to the motor
    motor.setTargetPower(velocityPid.getOutput()); 
    motor.update(deltaTime);

    // Start positional verification
    verifier.update(currentPosition);
}