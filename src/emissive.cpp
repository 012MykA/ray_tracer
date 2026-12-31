#include "emissive.hpp"

Emissive::Emissive(const Color& light) : m_Light(light) {}

Color Emissive::Emitted() const { return m_Light; }
