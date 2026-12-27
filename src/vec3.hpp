#pragma once

#include <cmath>
#include <format>
#include <string>

struct Vec3;

using Color = Vec3;
using Point3 = Vec3;

struct Vec3 {
  union {
    struct {
      float x, y, z;
    };
    struct {
      float r, g, b;
    };

    float data[3];
  };

  explicit Vec3(float value) : x{value}, y{value}, z{value} {}
  Vec3(float _x, float _y, float _z) : x{_x}, y{_y}, z{_z} {}
  Vec3() : Vec3(0.0f) {}

  Vec3 operator-() const { return Vec3(-x, -y, -z); }
  float operator[](int i) const { return data[i]; }
  float& operator[](int i) { return data[i]; }

  Vec3& operator+=(const Vec3& v) {
    data[0] += v.data[0];
    data[1] += v.data[1];
    data[2] += v.data[2];
    return *this;
  }

  Vec3& operator*=(float scalar) {
    data[0] *= scalar;
    data[1] *= scalar;
    data[2] *= scalar;
    return *this;
  }

  Vec3& operator/=(float scalar) { return *this *= 1 / scalar; }

  float length_squared() const { return x * x + y * y + z * z; }

  float length() const { return std::sqrt(length_squared()); }

  std::string repr() const { return std::format("Vec3({}; {}; {})", x, y, z); }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {
  return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vec3 operator-(const Vec3& a, const Vec3& b) {
  return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vec3 operator*(const Vec3& a, const Vec3& b) {
  return Vec3(a.x * b.x, a.y * b.y, a.z * b.z);
}

inline Vec3 operator+(const Vec3& v, float scalar) {
  return Vec3(v.x + scalar, v.y + scalar, v.z + scalar);
}

inline Vec3 operator+(float scalar, const Vec3& v) { return v + scalar; }

inline Vec3 operator*(float scalar, const Vec3& v) {
  return Vec3(scalar * v.x, scalar * v.y, scalar * v.z);
}

inline Vec3 operator*(const Vec3& v, float scalar) { return scalar * v; }

inline Vec3 operator/(const Vec3& v, float scalar) { return (1 / scalar) * v; }

inline Vec3 unit_vector(const Vec3& v) { return v / v.length(); }

inline float dot(const Vec3& a, const Vec3& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
