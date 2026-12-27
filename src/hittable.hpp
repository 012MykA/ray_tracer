#pragma once

#include "ray.hpp"

struct HitRecord {
  Point3 p;
  Vec3 normal;
  float t;
  bool front_face;

  void set_face_normal(const Ray& r, const Vec3& outward_normal);
};

class Hittable {
 public:
  virtual ~Hittable() = default;

  virtual bool Hit(const Ray& ray, float ray_tmin, float ray_tmax,
                   HitRecord& rec) const = 0;
};
