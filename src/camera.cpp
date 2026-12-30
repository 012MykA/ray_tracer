#include "camera.hpp"

#include <algorithm>
#include <cassert>
#include <execution>
#include <format>
#include <iostream>
#include <mutex>
#include <ranges>
#include <thread>

#include "material.hpp"
#include "timer.hpp"
#include "utils.hpp"

#define SHOW_RENDER_PROGRESS 1

Camera::Camera(uint32_t image_width, uint32_t image_height)
    : m_ImageWidth(image_width), m_ImageHeight(image_height) {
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
}

Image Camera::Render(const Hittable& world) const {
  const float img_size =
      m_ImageWidth * m_ImageHeight * sizeof(Color) / 1024.0f / 1024.0f;
  std::cout << std::format("[Image] {}x{}, {:.1f} Mb", m_ImageWidth,
                           m_ImageHeight, img_size)
            << std::endl;

#if CAMERA_RENDER_COUNDOWN
  for (size_t i = CAMERA_RENDER_COUNDOWN; i-- > 0;) {
    std::cout << "\r[Camera] Render will start in " << i + 1 << std::flush;
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
  std::cout << "\r                                " << std::flush;
#endif

  Image result{m_ImageWidth, m_ImageHeight};

#if SHOW_RENDER_PROGRESS
  uint32_t progress{0};
  std::mutex cmd_mtx;
#endif

  Timer render_timer;

  auto y_it = std::views::iota(0u, m_ImageHeight);
  std::for_each(
      std::execution::par_unseq, y_it.begin(), y_it.end(), [&](uint32_t y) {
        for (uint32_t x = 0; x < m_ImageWidth; ++x) {
          Color pixel_color;
          for (uint32_t sample = 0; sample < m_SamplesPerPixel; ++sample) {
            pixel_color += TraceRay(GetRay(x, y), world, m_MaxDepth);
          }
          result.SetPixel(x, y, pixel_color / m_SamplesPerPixel);
        }
#if SHOW_RENDER_PROGRESS
        std::lock_guard<std::mutex> lock(cmd_mtx);
        progress++;
        std::cout << "\r[Camera] Rendering: " << progress * 100 / m_ImageHeight
                  << '%' << std::flush;
#endif
      });

  std::cout << "\r[Camera] Rendered in ";
  if (float elapsed = render_timer.ElapsedMilliseconds(); elapsed < 1000.0f) {
    std::cout << elapsed << "ms";
  } else {
    std::cout << render_timer.ElapsedSeconds() << "s";
  }
  std::cout << std::endl;

  return result;
}

void Camera::SetSampleCount(uint32_t samples) {
  assert(samples >= 1);
  m_SamplesPerPixel = std::max(1u, samples);
}

void Camera::SetMaxDepth(uint32_t depth) {
  assert(depth >= 1);
  m_MaxDepth = std::max(1u, depth);
}

Color Camera::SkyColor(const Ray& r) const {
  Vec3 unit_direction = normalize(r.direction);
  auto a = 0.5 * (unit_direction.y + 1.0);
  return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

Color Camera::TraceRay(const Ray& ray, const Hittable& world,
                       uint32_t depth) const {
  if (depth <= 0) {
    return Color(0.0f);
  }

  HitRecord rec;
  if (world.Hit(ray, m_RayT, rec)) {
    Ray scattered;
    Color attenuation;
    if (rec.mat->Scatter(ray, rec, attenuation, scattered)) {
      return attenuation * TraceRay(scattered, world, depth - 1);
    }
    return Color(0.0f);
  }
  return SkyColor(ray);
}

Ray Camera::GetRay(uint32_t x, uint32_t y) const {
  Vec3 offset = SampleSquare();
  Point3 pixel_sample = m_Pixel00Loc + (x + offset.x) * m_PixelDeltaU +
                        (y + offset.y) * m_PixelDeltaV;

  Point3 origin = m_CameraCenter;
  Vec3 direction = pixel_sample - origin;

  return Ray{origin, direction};
}

Vec3 Camera::SampleSquare() const {
  return Vec3(random_float() - 0.5f, random_float() - 0.5f, 0.0f);
}
