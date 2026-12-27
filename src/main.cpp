#include <iostream>
#include <limits>
#include <optional>
#include <vector>

#include "hittable_list.hpp"
#include "image.hpp"
#include "ray.hpp"
#include "sphere.hpp"

namespace {

constexpr float infinity = std::numeric_limits<float>::max();

Color SkyColor(const Ray& r) {
  Vec3 unit_direction = unit_vector(r.direction);
  auto a = 0.5 * (unit_direction.y + 1.0);
  return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

Color RayColor(const Ray& r, const HittableList& world) {
  HitRecord hit;
  if (world.Hit(r, 0, infinity, hit)) {
    return (hit.normal + 1.0f) * 0.5f;
  }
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

  HittableList world;
  world.Add(std::make_shared<Sphere>(Point3{0, 0, -1}, 0.5f));
  world.Add(std::make_shared<Sphere>(Point3{0, -100.5, -1}, 100));

  Image img{image_width, image_height};
  for (uint32_t y = 0; y < image_height; ++y) {
    for (uint32_t x = 0; x < image_width; ++x) {
      Vec3 dir = pixel00_loc - camera_center + ((float)x * pixel_delta_u) +
                 ((float)y * pixel_delta_v);
      Ray r{camera_center, dir};
      Color col = RayColor(r, world);
      img.SetPixel(x, y, col);
    }
  }

  img.Save("result.png");
}
