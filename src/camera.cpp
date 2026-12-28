#include "camera.hpp"

#include <iostream>

Camera::Camera(float aspect_ratio, uint32_t image_height)
    : m_AspectRatio{aspect_ratio}, m_ImageHeight{image_height} {
  m_ImageWidth = image_height * aspect_ratio;

  m_FocalLength = {1.0f};
  m_CameraCenter = {0, 0, 0};

  float viewport_height = 2.0f;
  float viewport_width =
      viewport_height * (static_cast<float>(m_ImageWidth) / m_ImageHeight);

  Vec3 viewport_u{viewport_width, 0, 0};
  Vec3 viewport_v{0, -viewport_height, 0};

  m_PixelDeltaU = viewport_u / m_ImageWidth;
  m_PixelDeltaV = viewport_v / m_ImageHeight;

  Point3 viewport_upper_left = m_CameraCenter - Vec3(0, 0, m_FocalLength) -
                               viewport_u / 2 - viewport_v / 2;

  m_Pixel00Loc = viewport_upper_left + 0.5f * (m_PixelDeltaU + m_PixelDeltaV);

  std::cout << "[Camera] Resolution: " << m_ImageWidth << 'x' << m_ImageHeight
            << std::endl;
}

Image Camera::Render(const Hittable& world) const {
  Image result{m_ImageWidth, m_ImageHeight};

  for (uint32_t y = 0; y < m_ImageHeight; ++y) {
    for (uint32_t x = 0; x < m_ImageWidth; ++x) {
      Point3 pixel_center = m_Pixel00Loc +
                            static_cast<float>(x) * m_PixelDeltaU +
                            static_cast<float>(y) * m_PixelDeltaV;
      Vec3 dir = pixel_center - m_CameraCenter;
      Ray ray{m_CameraCenter, dir};

      Color color = RayColor(ray, world);
      result.SetPixel(x, y, color);
    }
  }

  return result;
}

Color Camera::SkyColor(const Ray& r) const {
  Vec3 unit_direction = unit_vector(r.direction);
  auto a = 0.5 * (unit_direction.y + 1.0);
  return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

Color Camera::RayColor(const Ray& r, const Hittable& world) const {
  HitRecord hit_rec;
  if (world.Hit(r, m_RayTmin, m_RayTmax, hit_rec)) {
    return (hit_rec.normal + 1.0f) * 0.5f;
  }
  return SkyColor(r);
}
