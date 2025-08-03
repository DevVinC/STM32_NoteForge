#include "PositionVerifier.h"
#include <Arduino.h>

PositionVerifier::PositionVerifier(long tolerance, unsigned long stabilityTime)
    : tolerance(tolerance), stabilityTime(stabilityTime) { };

void PositionVerifier::startVerification(long targetPosition) {
    this->targetPosition = targetPosition;
    stableSince = 0;
    startTime = millis();
    verifying = true;
}

void PositionVerifier::connect(CallbackFunc callback) {
    onTargetVerified = callback;
}

void PositionVerifier::update(long currentPosition) {
    unsigned long elapsedTime = 0.f;
    if (this->verifyPosition(currentPosition, &elapsedTime)) {
        if (this->onTargetVerified) {
            onTargetVerified(currentPosition, elapsedTime);
            this->stopVerification(); // One shot only
        } else {
            Serial.println("Callback not set.");
        }
    }
}

void PositionVerifier::stopVerification() {
    verifying = false;
}

bool PositionVerifier::verifyPosition(long currentPosition, unsigned long* elapsedTime) {
    if (!verifying) return false;

    long positionError = abs(currentPosition - targetPosition);
    unsigned long currentTime = millis();

    if (positionError <= tolerance) {
        *elapsedTime = currentTime - stableSince;
        if (stableSince == 0) stableSince = currentTime;
        if (*elapsedTime >= stabilityTime) {
            return true;
        }
    } else {
        stableSince = 0;
    }

    return false;
}
