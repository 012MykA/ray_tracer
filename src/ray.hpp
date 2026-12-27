#pragma once

#include "vec3.hpp"

struct Ray {
  Point3 origin;
  Vec3 direction;

  Point3 at(float t) const { return origin + t * direction; }
};
