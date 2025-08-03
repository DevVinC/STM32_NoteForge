#include "ACS712T.h"

ACS712T::ACS712T(uint8_t pin) {
    sensorPin = pin;
}

void ACS712T::initialize() {
    pinMode(sensorPin, INPUT);
    calibrateSensor();
}

void ACS712T::calibrateSensor() {
    long sum = 0;
    const int samples = 1000;
    for (int i = 0; i < samples; i++) {
        sum += analogRead(sensorPin);
        delay(1); 
    }
    zeroOffset = sum / samples;
}

void ACS712T::update() {
    float current = readCurrent();
    if (current >= currentLimit && protectionCallback) {
        protectionCallback(current);
    }
    this->lastCurrentRead = current;
}

void ACS712T::setCurrentLimit(float limit) {
    this->currentLimit = limit;
}

float ACS712T::readCurrent() {
    int sensorValue = analogRead(sensorPin);
    float voltage = (sensorValue - zeroOffset) * (3.3 / 4095.0);
    float current = voltage / sensitivity;
    return current;
}

void ACS712T::connect(ProtectionCallback callback) {
    protectionCallback = callback;
}

float ACS712T::getOutput() {
    return this->lastCurrentRead;
}
