#pragma once

#include "material.hpp"

class Emissive : public Material {
 public:
  Emissive(const Color& color, float intensity);

  Color Emitted() const override;

 private:
  Color m_Emission;
};
