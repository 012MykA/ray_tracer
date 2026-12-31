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
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return *this;
  }

  Vec3& operator*=(float scalar) {
    this->x *= scalar;
    this->y *= scalar;
    this->z *= scalar;
    return *this;
  }

  Vec3& operator/=(float scalar) { return *this *= 1 / scalar; }

  float length_squared() const { return x * x + y * y + z * z; }

  float length() const { return std::sqrt(length_squared()); }

  bool near_zero() const {
    float s = 1e-8;
    return (std::abs(x) < s) && (std::abs(y) < s) && (std::abs(z) < s);
  }

  std::string repr() const {
    return std::format("[{:.3f}, {:.3f}, {:.3f}]", x, y, z);
  }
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

inline Vec3 normalize(const Vec3& v) { return v / v.length(); }

inline float dot(const Vec3& a, const Vec3& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec3 reflect(const Vec3& v, const Vec3& n) {
  return v - 2.0f * dot(v, n) * n;
}

inline Vec3 refract(const Vec3& uv, const Vec3& n, float etai_over_etat) {
  float cos_theta = std::min(dot(-uv, n), 1.0f);
  Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
  Vec3 r_out_parallel =
      -std::sqrt(std::abs(1.0f - r_out_perp.length_squared())) * n;
  return r_out_perp + r_out_parallel;
}

inline Vec3 cross(const Vec3& u, const Vec3& v) {
  return Vec3(u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z,
              u.x * v.y - u.y * v.x);
}
