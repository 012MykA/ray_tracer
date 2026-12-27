#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

#include "vec3.hpp"

class Image {
 public:
  Image(uint32_t width, uint32_t height);
  ~Image();

  const Color& GetPixel(uint32_t x, uint32_t y) const;
  void SetPixel(uint32_t x, uint32_t y, const Color& color);

  uint32_t GetWidth() const { return m_Width; }
  uint32_t GetHeight() const { return m_Height; }

  void Save(const std::filesystem::path& filename) const;

 private:
  uint32_t m_Width;
  uint32_t m_Height;
  std::vector<Color> m_Pixels;
};
