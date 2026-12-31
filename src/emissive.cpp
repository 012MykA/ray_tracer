#include "emissive.hpp"

Emissive::Emissive(const Color& color, float intensity)
    : m_Light(color * intensity) {}

Color Emissive::Emitted() const { return m_Light; }
