#pragma once

#include "Constants.h"

inline double microsToSeconds(double microseconds) {
    return microseconds / 1000000.0;
}

// inline double pulsesToMetrics(bool axis, long pulses) {
//     if (axis == AXIS_X) return pulses / PULSES_PER_CENTIMETER_X;
//     if (axis == AXIS_Y) return pulses / PULSES_PER_CENTIMETER_Y;
// }

// inline double metricsToPulses(bool axis, long units) {
//     if (axis == AXIS_X) return units * PULSES_PER_CENTIMETER_X;
//     if (axis == AXIS_Y) return units * PULSES_PER_CENTIMETER_Y;
// }
