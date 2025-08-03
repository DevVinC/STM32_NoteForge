#pragma once

#include <Arduino.h>

class ACS712T {
public:
    using ProtectionCallback = void(*)(float);
    
    ACS712T() = default;
    ACS712T(uint8_t pin);

    void initialize();
    void update();
    void setCurrentLimit(float limit);
    void connect(ProtectionCallback callback);
    float getOutput();

private:
    float lastCurrentRead = 0.f;
    int sensorPin = 0;
    ProtectionCallback protectionCallback = nullptr;
    float currentLimit = 0.0f;
    int zeroOffset = 2048;
    const float sensitivity = 0.122;

    void calibrateSensor();
    float readCurrent();
};