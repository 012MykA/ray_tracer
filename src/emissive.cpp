#include "emissive.hpp"

Emissive::Emissive(const Color& color, float intensity)
    : m_Emission(color * intensity) {}

Color Emissive::Emitted() const { return m_Emission; }
