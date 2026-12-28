#pragma once

#include <numbers>

constexpr float PI = std::numbers::pi;

inline float radians(float degrees) { return degrees * PI / 180.0f; }

inline float degrees(float radians) { return radians * 180.0f / PI; }

// random float in [min, max]
float rnd_flt(float min = 0.0f, float max = 1.0f);
