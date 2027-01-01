#pragma once

#include <cstdint>

#include "hittable.hpp"
#include "image.hpp"
#include "ray.hpp"

class Camera {
 public:
  uint32_t image_width{1920};
  uint32_t image_height{1080};
  uint32_t samples_per_pixel = 10;
  uint32_t max_depth = 10;

  float fov = 45.0f;
  Point3 look_from{0, 0, 1};
  Point3 look_at{0, 0, 0};
  Vec3 up{0, 1, 0};

  float defocus_angle = 0.0f;
  float focus_dist = 10.0f;

 public:
  Camera() = default;

  Image Render(const Hittable& world);

 private:
  void Init();

  Color SkyColor(const Ray& r) const;
  Color TraceRay(const Ray& ray, const Hittable& world, uint32_t depth) const;

  Ray GetRay(uint32_t x, uint32_t y) const;
  Vec3 SampleSquare() const;
  Point3 DefocusDiskSample() const;

 private:
  Point3 m_CameraCenter{0, 0, 0};
  Vec3 m_PixelDeltaU;
  Vec3 m_PixelDeltaV;
  Point3 m_Pixel00Loc;
  Vec3 u, v, w;
  Vec3 m_DefocusDiskU;
  Vec3 m_DefocusDiskV;

  Interval m_RayT{0.001f, std::numeric_limits<float>::max()};
};
