#include <iostream>
#include <optional>
#include <vector>

#include "image.hpp"
#include "ray.hpp"
#include "sphere.hpp"

namespace {

Color SkyColor(const Ray& r) {
  Vec3 unit_direction = unit_vector(r.direction);
  auto a = 0.5 * (unit_direction.y + 1.0);
  return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

std::optional<float> HitSphere(const Ray& r, const Sphere& sphere) {
  Vec3 oc = sphere.center - r.origin;

  float a = r.direction.length_squared();
  float half_b = dot(oc, r.direction);
  float c = oc.length_squared() - sphere.radius * sphere.radius;

  float discr = half_b * half_b - a * c;

  if (discr < 0.0f) {
    return std::nullopt;
  }
  return (half_b - std::sqrt(discr)) / a;
}

Sphere sphere{Point3(0, 0, -1), 0.5f};

Color RayColor(const Ray& r) {
  std::optional<float> hit = HitSphere(r, sphere);
  if (hit.has_value()) {
    float t = hit.value();
    if (t >= 0.0f) {
      Point3 hit_point = r.at(t);
      Vec3 normal = (unit_vector(hit_point - sphere.center) + 1.0f) * 0.5f;
      return normal;
    }
  }

  // Sky
  return SkyColor(r);
}

}  // namespace

int main() {
  float aspect_ratio = 16.0 / 9.0;
  uint32_t image_height = 1080;
  uint32_t image_width = image_height * aspect_ratio;

  std::cout << "Resolution: " << image_width << 'x' << image_height << '\n';

  // Camera
  Point3 camera_center{0, 0, 0};
  float focal_length = 1.0f;

  float viewport_height = 2.0f;
  float viewport_width =
      viewport_height * (static_cast<float>(image_width) / image_height);

  Vec3 viewport_u{viewport_width, 0, 0};
  Vec3 viewport_v{0, -viewport_height, 0};

  Vec3 pixel_delta_u = viewport_u / image_width;
  Vec3 pixel_delta_v = viewport_v / image_height;

  Point3 viewport_upper_left = camera_center - Vec3(0, 0, focal_length) -
                               viewport_u / 2 - viewport_v / 2;
  Point3 pixel00_loc =
      viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);

  Image img{image_width, image_height};
  for (uint32_t y = 0; y < image_height; ++y) {
    for (uint32_t x = 0; x < image_width; ++x) {
      Vec3 dir = pixel00_loc - camera_center + ((float)x * pixel_delta_u) +
                 ((float)y * pixel_delta_v);
      Ray r{camera_center, dir};
      Color col = RayColor(r);
      img.SetPixel(x, y, col);
    }
  }

  img.Save("result.png");
}
