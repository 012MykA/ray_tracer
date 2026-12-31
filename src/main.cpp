#include "camera.hpp"
#include "dielectric.hpp"
#include "emissive.hpp"
#include "hittable_list.hpp"
#include "lambertian.hpp"
#include "material.hpp"
#include "metal.hpp"
#include "scene_parser.hpp"
#include "sphere.hpp"
#include "utils.hpp"

namespace {
constexpr float aspect_ratio = 16.0f / 9.0f;
constexpr uint32_t image_height = 1080;
constexpr auto image_width = static_cast<uint32_t>(image_height * aspect_ratio);
}  // namespace

int main(int argc, char const* argv[]) {
  HittableList world;
  ParseScene("config/scene.json", world);

  Camera cam;
  ParseCamera("config/camera.json", cam);

  const char* output = "result.png";
  if (argc > 1) {
    output = argv[1];
  }

  Image img = cam.Render(world);
  img.Save(output);
}
