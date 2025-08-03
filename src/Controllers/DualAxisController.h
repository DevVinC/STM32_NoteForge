#pragma once

#include "Controllers/SingleAxisController.h"
#include "WireConfig.h"

class DualAxisController {
public:
    SingleAxisController axisCtrlX;
    SingleAxisController axisCtrlY;

    DualAxisController() {
        axisCtrlX = SingleAxisController(
            DCMotor(PIN_MOTOR_1A, PIN_MOTOR_1B, PIN_MOTOR_PWM_1),
            Encoder(PIN_ENCODER_1A, PIN_ENCODER_1B),
            PositionalPID(0.005f, 0.f, 0.f),
            VelocityPID(6.0f, 0.001f, 1.f),
            PositionVerifier(5, 50)
        );

        axisCtrlY = SingleAxisController(
            DCMotor(PIN_MOTOR_1A, PIN_MOTOR_1B, PIN_MOTOR_PWM_1),
            Encoder(PIN_ENCODER_1A, PIN_ENCODER_1B),
            PositionalPID(0.005f, 0.f, 0.f),
            VelocityPID(6.0f, 0.001f, 1.f),
            PositionVerifier(5, 50)
        );

//         axisCtrlX.verifier.connect([](long current, unsigned long elapsed) {
//             long error = axisCtrlX.getTargetPosition() - position;
//             Serial.println("Error= " + String(error) + ", elapsed=" + String(timeElapsed));
//         });
// +++++  
//         axisCtrlY.verifier.connect([](long current, unsigned long elapsed) {
//             long error = axisCtrlY.getTargetPosition() - position;
//             Serial.println("Error= " + String(error) + ", elapsed=" + String(timeElapsed));  
//         });
    }

    void initialize() {
        axisCtrlX.initialize();
        axisCtrlY.initialize();
    }

    void moveToAbsolute(long x, long y) {
        long increments = 5;
        long length = sqrt(x*x + y*y);
        float slope = y / x;

        // for (int i = 0; i < length / increments; i++) {
        //     long x = 
        // }
    }

    void moveToIncrements(long x, long y) {

    }

    void moveStraight(bool axis, long increments) {
        // if (axis) {
            
        // }
    }

    void moveDiagonal(long x, long y) {

    }

    void moveCircle() {

    }

private:
};