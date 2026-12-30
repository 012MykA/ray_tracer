#include "metal.hpp"

#include "utils.hpp"

Metal::Metal(const Color& albedo, float fuzz)
    : m_Albedo(albedo), m_Fuzz(fuzz) {}

bool Metal::Scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
                    Ray& scattered) const {
  Vec3 reflected = reflect(r_in.direction, rec.normal);
  Vec3 scattered_dir = normalize(reflected) + (m_Fuzz * random_unit_vec3());

  scattered.origin = rec.p;
  scattered.direction = scattered_dir;
  attenuation = m_Albedo;

  return dot(scattered.direction, rec.normal) > 0.0f;
}
