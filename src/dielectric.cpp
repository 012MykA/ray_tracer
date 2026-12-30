#include "dielectric.hpp"

#include "utils.hpp"

Dielectric::Dielectric(float refraction_index)
    : m_RefractionIndex(refraction_index) {}

bool Dielectric::Scatter(const Ray& r_in, const HitRecord& rec,
                         Color& attenuation, Ray& scattered) const {
  attenuation = Color(1.0f);
  float ri = rec.front_face ? (1.0f / m_RefractionIndex) : m_RefractionIndex;

  Vec3 unit_dir = normalize(r_in.direction);
  float cos_theta = std::min(dot(-unit_dir, rec.normal), 1.0f);
  float sin_theta = std::sqrt(1.0f - cos_theta * cos_theta);

  bool cannot_refract = ri * sin_theta > 1.0f;
  Vec3 direction;
  if (cannot_refract || reflectance(cos_theta, ri) > random_float())
    direction = reflect(unit_dir, rec.normal);
  else
    direction = refract(unit_dir, rec.normal, ri);

  scattered = Ray(rec.p, direction);
  return true;
}

float Dielectric::reflectance(float cosine, float refraction_index) {
  float r0 = (1.0f - refraction_index) / (1 + refraction_index);
  r0 = r0 * r0;
  return r0 + (1.0f - r0) * std::pow((1.0f - cosine), 5);
}
