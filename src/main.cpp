#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "bvh.hpp"
#include "camera.hpp"
#include "hittable_list.hpp"
#include "rtweekend_scene.hpp"
#include "scene_parser.hpp"

int main(int argc, char const* argv[]) {
  std::vector<std::string> args(argv, argv + argc);

  HittableList world;
  // ParseScene("config/scene.json", world);
  SetupRTWeekendScene(world);

  if (!std::ranges::contains(args, "--nobvh")) {
    world = HittableList(std::make_shared<BVHNode>(world));
    std::cout << "Using BVH optimization" << std::endl;
  }

  Camera cam;
  ParseCamera("config/camera.json", cam);

  const char* output = "result.png";
  Image img = cam.Render(world);
  img.Save(output);
}
