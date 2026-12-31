#pragma once

#include "material.hpp"

class Emissive : public Material {
 public:
  Emissive(const Color& light);

  Color Emitted() const override;

 private:
  Color m_Light;
};