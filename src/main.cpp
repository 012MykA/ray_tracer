#include <thread>

#include "camera.hpp"
#include "hittable_list.hpp"
#include "rtweekend_scene.hpp"
#include "scene_parser.hpp"

int main(int argc, char const* argv[]) {
  HittableList world;
  // ParseScene("config/scene.json", world);
  SetupRTWeekendScene(world);

  Camera cam;
  ParseCamera("config/camera.json", cam);

  const char* output = "result.png";
  if (argc > 1) {
    output = argv[1];
  }

  Image img = cam.Render(world);
  img.Save(output);
}
