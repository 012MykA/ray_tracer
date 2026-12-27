#pragma once

struct Vec3 {
  Vec3(float value) : x{value}, y{value}, z{value} {}
  Vec3(float _x, float _y, float _z) : x{_x}, y{_y}, z{_z} {}
  Vec3() : Vec3(0.0f) {}

  union {
    struct {
      float x, y, z;
    };
    struct {
      float r, g, b;
    };
  };
};

using Color = Vec3;
using Point3 = Vec3;
