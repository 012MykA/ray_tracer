#include "aabb.hpp"

#include <algorithm>

AABB::AABB(const Point3& a, const Point3& b)
    : x(a.x < b.x ? Interval(a.x, b.x) : Interval(b.x, a.x)),
      y(a.y < b.y ? Interval(a.y, b.y) : Interval(b.y, a.y)),
      z(a.z < b.z ? Interval(a.z, b.z) : Interval(b.z, a.z)) {}

AABB::AABB(const AABB& box0, const AABB& box1)
    : x(Interval(box0.x, box1.x)),
      y(Interval(box0.y, box1.y)),
      z(Interval(box0.z, box1.z)) {}

bool AABB::Hit(const Ray& r, Interval ray_t) const {
  for (int axis = 0; axis < 3; ++axis) {
    const Interval& ax = AxisInterval(axis);
    const float adinv = 1.0f / r.direction[axis];

    float t0 = (ax.min - r.origin[axis]) * adinv;
    float t1 = (ax.max - r.origin[axis]) * adinv;

    if (t0 < t1) {
      if (t0 > ray_t.min) ray_t.min = t0;
      if (t1 < ray_t.max) ray_t.max = t1;
    } else {
      if (t1 > ray_t.min) ray_t.min = t1;
      if (t0 < ray_t.max) ray_t.max = t0;
    }

    if (ray_t.max <= ray_t.min) return false;
  }
  return true;
}

const Interval& AABB::AxisInterval(int axis) const {
  if (axis == 1)
    return y;
  else if (axis == 2)
    return z;
  return x;
}

int AABB::LongestAxis() const {
  if (x.Size() > y.Size()) return x.Size() > z.Size() ? 0 : 2;
  return y.Size() > z.Size() ? 1 : 2;
}
