#pragma once

#include <numbers>

constexpr float PI = std::numbers::pi;

inline float radians(float degrees) { return degrees * PI / 180.0f; }

inline float degrees(float radians) { return radians * 180.0f / PI; }

// Random float in [min, max] range
float random_float(float min = 0.0f, float max = 1.0f);
