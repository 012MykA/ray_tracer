#include "sphere.hpp"

Sphere::Sphere(Point3 center, float radius, std::shared_ptr<Material> mat)
    : m_Center(center), m_Radius(radius), m_Mat(std::move(mat)) {
  Vec3 rvec(m_Radius);
  m_Box = AABB(m_Center - rvec, m_Center + rvec);
}

bool Sphere::Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const {
  Vec3 oc = m_Center - ray.origin;

  float a = ray.direction.length_squared();
  float half_b = dot(oc, ray.direction);
  float c = oc.length_squared() - m_Radius * m_Radius;

  float discr = half_b * half_b - a * c;

  if (discr < 0.0f) return false;

  float dsqrt = std::sqrt(discr);

  float root = (half_b - dsqrt) / a;
  if (!ray_t.Surrounds(root)) {
    root = (half_b + dsqrt) / a;
    if (!ray_t.Surrounds(root)) {
      return false;
    }
  }

  rec.t = root;
  rec.p = ray.at(rec.t);
  rec.set_face_normal(ray, ((rec.p - m_Center) / m_Radius));
  rec.mat = m_Mat.get();

  return true;
}

AABB Sphere::BoundingBox() const { return m_Box; }
