#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class Display : public Adafruit_SSD1306 {
public:
    Display() = default;

    Display(uint8_t sda, uint8_t scl);

    void initialize();
};

