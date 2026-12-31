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

Image Camera::Render(const Hittable& world) {
  Init();

  const float img_size =
      image_width * image_height * sizeof(Color) / 1024.0f / 1024.0f;
  std::cout << std::format("[Camera] {}x{}, {:.1f} Mb", image_width,
                           image_height, img_size)
            << std::endl;

#if CAMERA_RENDER_COUNDOWN
  for (size_t i = CAMERA_RENDER_COUNDOWN; i-- > 0;) {
    std::cout << "\r[Camera] Render will start in " << i + 1 << std::flush;
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
  std::cout << "\r                                " << std::flush;
#endif

  Image result{image_width, image_height};

#if SHOW_RENDER_PROGRESS
  uint32_t progress{0};
  std::mutex cmd_mtx;
#endif

  Timer render_timer;

  auto y_it = std::views::iota(0u, image_height);
  std::for_each(std::execution::par, y_it.begin(), y_it.end(), [&](uint32_t y) {
    for (uint32_t x = 0; x < image_width; ++x) {
      Color pixel_color;
      for (uint32_t sample = 0; sample < samples_per_pixel; ++sample) {
        pixel_color += TraceRay(GetRay(x, y), world, max_depth);
      }
      result.SetPixel(x, y, pixel_color / samples_per_pixel);
    }
#if SHOW_RENDER_PROGRESS
    std::lock_guard<std::mutex> lock(cmd_mtx);
    progress++;
    std::cout << "\r[Camera] Rendering: " << progress * 100 / image_height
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

void Camera::Init() {
  m_CameraCenter = look_from;

  float focal_length = (look_from - look_at).length();
  float theta = radians(fov);
  float h = std::tan(theta / 2);
  float viewport_height = 2.0f * h * focal_length;
  float viewport_width =
      viewport_height * (static_cast<float>(image_width) / image_height);

  w = normalize(look_from - look_at);
  u = normalize(cross(up, w));
  v = cross(w, u);

  Vec3 viewport_u = viewport_width * u;
  Vec3 viewport_v = viewport_height * -v;

  m_PixelDeltaU = viewport_u / image_width;
  m_PixelDeltaV = viewport_v / image_height;

  Point3 viewport_upper_left =
      m_CameraCenter - (focal_length * w) - viewport_u / 2 - viewport_v / 2;

  m_Pixel00Loc = viewport_upper_left + 0.5f * (m_PixelDeltaU + m_PixelDeltaV);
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
    scattered.ior_stack = ray.ior_stack;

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
