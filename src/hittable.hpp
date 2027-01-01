#pragma once

#include <memory>

#include "aabb.hpp"
#include "interval.hpp"
#include "ray.hpp"

class Material;

struct HitRecord {
  Point3 p;
  Vec3 normal;
  const Material* mat;
  float t;
  bool front_face;

  void set_face_normal(const Ray& r, const Vec3& outward_normal);
};

class Hittable {
 public:
  virtual ~Hittable() = default;

  virtual bool Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const = 0;

  virtual AABB BoundingBox() const = 0;
};
