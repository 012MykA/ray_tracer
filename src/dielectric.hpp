#pragma once

#include "material.hpp"

class Dielectric : public Material {
 public:
  Dielectric(float refraction_index);

  bool Scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  static float reflectance(float cosine, float refraction_index);

 private:
  float m_RefractionIndex;
};
