#pragma once

#include <Arduino.h>

class Buzzer {
public:
    Buzzer() = default;

    Buzzer(uint8_t pin);

    void initialize();

    void stop();
    void play(float seconds=-1);
    void update();
    
private:
    uint8_t buzzerPin = 0;

    // Variables to manage the non-blocking timer
    unsigned long playStartTime = 0;
    unsigned long playDuration = 0;
    bool isPlaying = false;
};