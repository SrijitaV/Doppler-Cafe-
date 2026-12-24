#pragma once
#include <cmath>
constexpr float soundSpeed = 343;

// Positions in metres, velocity in m/s. Positive radial speed means approach.
inline float radialSpeed(float dx, float dy, float vx) {
    float distance = std::hypot(dx, dy);
    return distance > 0 ? vx * dx / distance : 0;
}
inline float heard(float sourceHz, float radial) {
    return sourceHz * soundSpeed / (soundSpeed - radial);
}
