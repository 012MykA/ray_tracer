#include "material.hpp"

bool Material::Scatter(const Ray& r_in, const HitRecord& rec,
                       Color& attenuation, Ray& scattered) const {
  return false;
}

Color Material::Emitted() const { return Color(0.0f); }
