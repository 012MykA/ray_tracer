#include "camera.hpp"
#include "dielectric.hpp"
#include "hittable_list.hpp"
#include "lambertian.hpp"
#include "material.hpp"
#include "metal.hpp"
#include "sphere.hpp"

namespace {
constexpr float aspect_ratio = 16.0f / 9.0f;
constexpr uint32_t image_height = 1080;
constexpr auto image_width = static_cast<uint32_t>(image_height * aspect_ratio);

constexpr float GLASS_IOR = 1.5f;
constexpr float AIR_IOR = 1.0f;
}  // namespace

int main() {
  auto mat_ground = std::make_shared<Lambertian>(Color(0.8f, 0.8f, 0.8f));
  auto mat_center = std::make_shared<Lambertian>(Color(0.1f, 0.2f, 0.5f));
  auto mat_left = std::make_shared<Dielectric>(GLASS_IOR);
  auto mat_bubble = std::make_shared<Dielectric>(AIR_IOR / GLASS_IOR);
  auto mat_right = std::make_shared<Metal>(Color(0.8f, 0.6f, 0.2f), 1.0f);

  HittableList world;
  world.Add(
      std::make_shared<Sphere>(Point3(0, -100.5f, -1), 100.0f, mat_ground));

  world.Add(std::make_shared<Sphere>(Point3(0, 0.01f, -1.1f), 0.5f, mat_left));
  world.Add(
      std::make_shared<Sphere>(Point3(0, 0.01f, -1.1f), 0.45f, mat_bubble));

  world.Add(
      std::make_shared<Sphere>(Point3(-0.8f, 0, -1.7f), 0.5f, mat_center));
  world.Add(std::make_shared<Sphere>(Point3(0.8f, 0, -1.7f), 0.5f, mat_right));

  Camera cam{image_width, image_height};

  Image img = cam.Render(world);
  img.Save("result.png");
}
