#pragma once

class PositionVerifier {
public:
    long tolerance = 5;
    unsigned long stabilityTime = 50;

    // Define a function pointer type
    typedef void (*CallbackFunc)(long, unsigned long);

    // Member to store the callback
    CallbackFunc onTargetVerified = nullptr;

    PositionVerifier() = default;

    PositionVerifier(long tolerance, unsigned long stabilityTime);

    void connect(CallbackFunc callback);

    void update(long currentPosition);

    void startVerification(long targetPosition);

    void stopVerification();

    bool verifyPosition(long currentPosition, unsigned long* elapsedTime);

private:
    long targetPosition;
    unsigned long stableSince;
    unsigned long startTime;
    bool verifying;
};