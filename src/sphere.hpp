#pragma once

#include "aabb.hpp"
#include "hittable.hpp"
#include "material.hpp"
#include "vec3.hpp"

class Sphere final : public Hittable {
 public:
  Sphere(Point3 center, float radius, std::shared_ptr<Material> mat);

  bool Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const override;

  AABB BoundingBox() const override;

 private:
  Point3 m_Center;
  float m_Radius;
  std::shared_ptr<Material> m_Mat;
  AABB m_Box;
};
