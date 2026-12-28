#pragma once

#include "material.hpp"

class Metal : public Material {
 public:
  Metal(const Color& albedo, float fuzz);

  bool Scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  Color m_Albedo;
  float m_Fuzz;
};
