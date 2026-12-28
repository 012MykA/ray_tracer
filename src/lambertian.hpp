#pragma once

#include "material.hpp"

class Lambertian : public Material {
 public:
  Lambertian(const Color& albedo);

  bool Scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  Color m_Albedo;
};
