#pragma once

template <typename T = float>
struct Vec3 {
  Vec3(T value) : x{value}, y{value}, z{value} {}
  Vec3(T _x, T _y, T _z) : x{_x}, y{_y}, z{_z} {}
  Vec3() : Vec3(0.0f) {}

  union {
    struct {
      T x, y, z;
    };
    struct {
      T r, g, b;
    };
  };
};
