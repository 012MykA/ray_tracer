#pragma once

#include <array>
#include <cstdint>

#include "vec3.hpp"

struct IorStack {
  std::array<float, 8> ior{1.0f};
  uint8_t size = 1;

  float Top() const { return ior[size - 1]; }

  float Below() const { return size > 1 ? ior[size - 2] : 1.0f; }

  void Push(float value) {
    if (size < ior.size()) ior[size++] = value;
  }

  void Pop() {
    if (size > 1) --size;
  }
};

struct Ray {
  Point3 origin;
  Vec3 direction;
  IorStack ior_stack{};

  Point3 at(float t) const { return origin + t * direction; }
};
