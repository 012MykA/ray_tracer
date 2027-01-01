#pragma once

#include "interval.hpp"
#include "ray.hpp"

struct AABB {
  Interval x, y, z;

  AABB() = default;
  AABB(const Point3& a, const Point3& b);
  AABB(const AABB& box0, const AABB& box1);

  bool Hit(const Ray& r, Interval ray_t) const;

 private:
  const Interval& AxisInterval(int exis) const;
};
