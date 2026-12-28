#include "camera.hpp"
#include "hittable_list.hpp"
#include "lambertian.hpp"
#include "material.hpp"
#include "metal.hpp"
#include "sphere.hpp"

namespace {
constexpr float aspect_ratio = 16.0f / 9.0f;
constexpr uint32_t image_height = 1080;
constexpr auto image_width = static_cast<uint32_t>(image_height * aspect_ratio);
}  // namespace

int main() {
  HittableList world;

  auto material_ground = std::make_shared<Lambertian>(Color(0.8f, 0.8f, 0.0f));
  auto material_center = std::make_shared<Lambertian>(Color(0.1f, 0.2f, 0.5f));
  auto material_left = std::make_shared<Metal>(Color(0.8f, 0.8f, 0.8f), 0.06f);
  auto material_right = std::make_shared<Metal>(Color(0.8f, 0.6f, 0.2f), 0.8f);

  world.Add(
      std::make_shared<Sphere>(Point3(0, -100.5, -1), 100.0f, material_ground));
  world.Add(
      std::make_shared<Sphere>(Point3(0, 0, -1.2), 0.5f, material_center));
  world.Add(std::make_shared<Sphere>(Point3(-1, 0, -1), 0.5f, material_left));
  world.Add(std::make_shared<Sphere>(Point3(1, 0, -1), 0.5f, material_right));

  Camera cam{image_width, image_height};

  Image img = cam.Render(world);
  img.Save("result.png");
}
