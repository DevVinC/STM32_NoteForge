#pragma once

#include <stdint.h>

class Encoder {
public:
    Encoder() = default;

    Encoder(uint8_t channelA, uint8_t channelB);

    void initialize();

    void update(long unsigned dt);
    double getVelocity();
    long getPosition();

private:
    volatile long position = 0;
    double velocity = 0.f;

    long prevPos = 0;
    unsigned long lastTime = 0;

    uint8_t channelA_pin = 0;
    uint8_t channelB_pin = 0;

    void encoderISR_A();
    void encoderISR_B();
};