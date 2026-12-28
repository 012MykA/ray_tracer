#pragma once

#include <cstdint>

#include "hittable.hpp"
#include "image.hpp"
#include "ray.hpp"

class Camera {
 public:
  Camera(float aspect_ratio, uint32_t image_height);

  Image Render(const Hittable& world) const;

  void SetSampleCount(uint32_t samples);
  void SetMaxDepth(uint32_t depth);

 private:
  Color SkyColor(const Ray& r) const;
  Color TraceRay(const Ray& ray, const Hittable& world, uint32_t depth) const;

  Ray GetRay(uint32_t x, uint32_t y) const;
  Vec3 SampleSquare() const;

 private:
  float m_AspectRatio;
  uint32_t m_ImageHeight;
  uint32_t m_ImageWidth;

  float m_FocalLength;
  Point3 m_CameraCenter;
  Vec3 m_PixelDeltaU;
  Vec3 m_PixelDeltaV;
  Point3 m_Pixel00Loc;

  Interval m_RayT{0.001f, std::numeric_limits<float>::max()};

  uint32_t m_SamplesPerPixel = 10;
  uint32_t m_MaxDepth = 50;
};
