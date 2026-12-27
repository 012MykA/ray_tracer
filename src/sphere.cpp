#include "sphere.hpp"

Sphere::Sphere(Point3 center, float radius)
    : m_Center(center), m_Radius(radius) {}

bool Sphere::Hit(const Ray& ray, float ray_tmin, float ray_tmax,
                 HitRecord& rec) const {
  Vec3 oc = m_Center - ray.origin;

  float a = ray.direction.length_squared();
  float half_b = dot(oc, ray.direction);
  float c = oc.length_squared() - m_Radius * m_Radius;

  float discr = half_b * half_b - a * c;

  if (discr < 0.0f) return false;

  float dsqrt = std::sqrt(discr);

  float root = (half_b - dsqrt) / a;
  if (root <= ray_tmin || root >= ray_tmax) {
    root = (half_b + dsqrt) / a;
    if (root <= ray_tmin || root >= ray_tmax) {
      return false;
    }
  }

  rec.t = root;
  rec.p = ray.at(rec.t);
  rec.set_face_normal(ray, ((rec.p - m_Center) / m_Radius));

  return true;
}
