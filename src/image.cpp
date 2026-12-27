#include "image.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <span>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

Image::Image(uint32_t width, uint32_t height)
    : m_Width(width), m_Height(height), m_Pixels(m_Width * m_Height) {}

Image::~Image() {}

const Color& Image::GetPixel(uint32_t x, uint32_t y) const {
  return m_Pixels[y * m_Width + x];
}

void Image::SetPixel(uint32_t x, uint32_t y, const Color& color) {
  m_Pixels[y * m_Width + x] = color;
}

static uint8_t LinearToSRGB8(float value) {
  // Positive
  value = std::max(0.0f, value);

  // Tonemapping
  value = std::clamp(value, 0.0f, 1.0f);

  // Gamma correction
  value = std::pow(value, 1.0f / 2.2f);

  value *= 255.999f;

  return static_cast<uint8_t>(value);
}

void Image::Save(const std::filesystem::path& filename) const {
  assert(m_Width != 0 && m_Height != 0);

  std::cout << "\r[Image] Saving: " << filename.string() << std::flush;

  int save_status = 0;
  constexpr uint32_t channels = 3;

  if (filename.extension() == ".hdr") {
    static_assert(sizeof(Color) == sizeof(float) * 3);

    save_status = stbi_write_hdr(filename.string().c_str(), m_Width, m_Height,
                                 channels, &m_Pixels[0].r);
  } else {
    std::vector<uint8_t> data(m_Width * m_Height * channels);
    for (uint32_t y = 0; y < m_Height; ++y) {
      for (uint32_t x = 0; x < m_Width; ++x) {
        const uint32_t pixel_index = y * m_Width + x;
        const Color& pixel = m_Pixels[pixel_index];

        const uint32_t index = pixel_index * channels;
        data[index + 0] = LinearToSRGB8(pixel.r);
        data[index + 1] = LinearToSRGB8(pixel.g);
        data[index + 2] = LinearToSRGB8(pixel.b);
      }
    }

    save_status = stbi_write_png(filename.string().c_str(), m_Width, m_Height,
                                 channels, data.data(), m_Width * channels);
  }
  if (!save_status) {
    std::cout << "\r[Image] failed to write image to file: "
              << filename.string() << std::endl;
  } else {
    std::cout << "\r[Image] Saved to file: " << filename.string() << std::endl;
  }
}
