#pragma once

#include "interval.hpp"
#include "ray.hpp"

struct AABB {
  Interval x, y, z;

  AABB() = default;
  constexpr AABB(const Interval& x, const Interval& y, const Interval& z)
      : x(x), y(y), z(z) {}
  AABB(const Point3& a, const Point3& b);
  AABB(const AABB& box0, const AABB& box1);

  bool Hit(const Ray& r, Interval ray_t) const;

  const Interval& AxisInterval(int axis) const;

  int LongestAxis() const;

  static const AABB empty;
  static const AABB universe;
};

inline constexpr AABB AABB::empty{Interval::empty, Interval::empty,
                                  Interval::empty};
inline constexpr AABB AABB::universe{Interval::universe, Interval::universe,
                                     Interval::universe};
