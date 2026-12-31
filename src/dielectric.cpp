#include "dielectric.hpp"

#include "utils.hpp"

Dielectric::Dielectric(float ior) : m_RefractionIndex(ior) {}

bool Dielectric::Scatter(const Ray& r_in, const HitRecord& rec,
                         Color& attenuation, Ray& scattered) const {
  attenuation = Color(1.0f);

  float from = r_in.ior_stack.Top();
  float to = rec.front_face ? m_RefractionIndex : r_in.ior_stack.Below();
  float ri = from / to;

  Vec3 unit_dir = normalize(r_in.direction);
  float cos_theta = std::min(dot(-unit_dir, rec.normal), 1.0f);
  float sin_theta = std::sqrt(1.0f - cos_theta * cos_theta);

  scattered.origin = rec.p;

  if (ri * sin_theta > 1.0f || reflectance(cos_theta, ri) > random_float()) {
    scattered.direction = reflect(unit_dir, rec.normal);  // стек не меняется
  } else {
    scattered.direction = refract(unit_dir, rec.normal, ri);
    if (rec.front_face)
      scattered.ior_stack.Push(m_RefractionIndex);
    else
      scattered.ior_stack.Pop();
  }

  return true;
}

float Dielectric::reflectance(float cosine, float refraction_index) {
  float r0 = (1.0f - refraction_index) / (1 + refraction_index);
  r0 = r0 * r0;
  return r0 + (1.0f - r0) * std::pow((1.0f - cosine), 5);
}
