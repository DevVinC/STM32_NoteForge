#include "Encoder.h"
#include <Arduino.h>

Encoder::Encoder(uint8_t channelA, uint8_t channelB) 
    : channelA_pin(channelA), channelB_pin(channelB) { }

void Encoder::initialize() {
    pinMode(channelA_pin, INPUT);
    pinMode(channelB_pin, INPUT);

    attachInterrupt(digitalPinToInterrupt(channelA_pin), [this]() { this->encoderISR_A(); }, CHANGE);
    attachInterrupt(digitalPinToInterrupt(channelB_pin), [this]() { this->encoderISR_B(); }, CHANGE);
}

void Encoder::update(long unsigned dt) {
    long positionDifference = this->position - prevPos;
    this->velocity = positionDifference / (double)dt;

    if (this->velocity > 200) {
        Serial.println("dakjdkasd");
        Serial.println(position);
        Serial.println(prevPos);
        Serial.println(dt);
    }
    
    // Update previous position and time for the next calculation
    prevPos = this->position;
}

long Encoder::getPosition() {
    return this->position;
}

double Encoder::getVelocity() {
    return this->velocity;
}

void Encoder::encoderISR_A() {
    if (digitalRead(channelA_pin) == digitalRead(channelB_pin)) {
        position++; } else { position--; }
}

void Encoder::encoderISR_B() {
    if (digitalRead(channelA_pin) != digitalRead(channelB_pin)) {
        position++; } else { position--; }
}