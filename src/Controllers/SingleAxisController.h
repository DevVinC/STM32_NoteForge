#pragma once

#include "Devices/DCMotor.h"
#include "Devices/Encoder.h"
#include "Devices/ACS712T.h"
#include "Controllers/PositionVerifier.h"
#include "PID/PositionalPID.h"
#include "PID/VelocityPID.h"

class SingleAxisController {
public:
    enum Status {
        Idle,
        Moving
    };

    PositionVerifier verifier;

    // flags
    bool controlMode = 0; // 0 for position, 1 for velocity
    bool active = 1;

    // Cascaded PID control
    PositionalPID positionalPid; 
    VelocityPID velocityPid;
    
    // Devices
    DCMotor motor;
    Encoder encoder;
    
    SingleAxisController() = default;

    SingleAxisController(
        const DCMotor& motorConfig, 
        const Encoder& encoderConfig, 
        const PositionalPID& positionalPidConfig,
        const VelocityPID& velocityPidConfig,
        const PositionVerifier& verifierConfig
    );

    void initialize();

    void setTargetPosition(long position);
    void setTargetVelocity(double velocity);
    long getTargetPosition();
    long getPosition();
    double getVelocity();
    double getTargetVelocity();

    void freeze(bool state);

    void update(unsigned long deltaTime);

private:
    long lastTargetPosition;
    double lastTargetVelocity;
    long currentPosition;
    double currentVelocity;
};  