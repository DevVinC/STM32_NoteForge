#include "Buzzer.h"

Buzzer::Buzzer(uint8_t pin) {
    buzzerPin = pin;
}

void Buzzer::initialize() {
    pinMode(buzzerPin, OUTPUT);
};

void Buzzer::play(float seconds) {
    // Convert seconds to milliseconds and start the buzzer
    playDuration = seconds * 1000;
    playStartTime = millis();
    isPlaying = true;
    digitalWrite(buzzerPin, HIGH); // Start the buzzer
}

void Buzzer::stop() {
    digitalWrite(buzzerPin, LOW);
    isPlaying = false;
}

void Buzzer::update() {
    // Check if the buzzer is currently playing
    if (isPlaying) {
        // If the specified time has elapsed, stop the buzzer
        if (millis() - playStartTime >= playDuration) {
            digitalWrite(buzzerPin, LOW); // Stop the buzzer
            isPlaying = false;
        }
    }
}
