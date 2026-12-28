#include "lambertian.hpp"

#include "utils.hpp"

Lambertian::Lambertian(const Color& albedo) : m_Albedo(albedo) {}

bool Lambertian::Scatter(const Ray& r_in, const HitRecord& rec,
                         Color& attenuation, Ray& scattered) const {
  Vec3 scattered_dir = rec.normal + random_unit_vec3();

  if (scattered_dir.near_zero()) scattered_dir = rec.normal;

  scattered.origin = rec.p;
  scattered.direction = scattered_dir;
  attenuation = m_Albedo;

  return true;
}
