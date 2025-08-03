#include "Display.h"
#include <Wire.h>

Display::Display(uint8_t sdaPin, uint8_t sclPin) : Adafruit_SSD1306(128, 64, &Wire, -1) {
    Wire.setSDA(sdaPin);
    Wire.setSCL(sclPin);
    Wire.begin();
}

void Display::initialize() {
    if (!this->begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;); // Stop execution if OLED initialization fails
    }
}



// void Display::update() {
//     int posX = Encoders::getPosition(AXIS_X);
//     int posY = Encoders::getPosition(AXIS_Y);

//     // Serial.println(posY);

//     // Display encoder positions
//     this->clearDisplay();
//     this->setTextSize(1); 
//     this->setCursor(0, 0);
//     this->print("X = ");
//     this->println(posX);
//     this->print("Y = ");
//     this->println(posY);
//     this->display();
// }
