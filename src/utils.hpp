#pragma once

#include <numbers>

#include "vec3.hpp"

constexpr float PI = std::numbers::pi;

inline float radians(float degrees) { return degrees * PI / 180.0f; }

inline float degrees(float radians) { return radians * 180.0f / PI; }

// Random float in [min, max) range
float random_float(float min = 0.0f, float max = 1.0f);

int random_int(int min, int max);

Vec3 random_vec3(float min = 0.0f, float max = 1.0f);

Vec3 random_unit_vec3();

Vec3 random_unit_vec3_on_hemisphere(const Vec3& normal);

Vec3 random_unit_vec3_on_disk();
