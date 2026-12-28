#pragma once

#include <numbers>

constexpr float PI = std::numbers::pi;

inline float radians(float degrees) { return degrees * PI / 180.0f; }

inline float degrees(float radians) { return radians * 180.0f / PI; }

// random float in [min, max]
float random_flt(float min, float max);
