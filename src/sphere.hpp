#pragma once

#include "hittable.hpp"
#include "vec3.hpp"

class Sphere final : public Hittable {
 public:
  Sphere(Point3 center, float radius);

  bool Hit(const Ray& ray, float ray_tmin, float ray_tmax,
           HitRecord& rec) const override;

 private:
  Point3 m_Center;
  float m_Radius;
};
