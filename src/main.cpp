#include "camera.hpp"
#include "hittable_list.hpp"
#include "sphere.hpp"

int main() {
  float aspect_ratio = 16.0f / 9.0f;
  uint32_t image_height = 1080;

  Camera cam{aspect_ratio, image_height};
  cam.SetSampleCount(10);

  HittableList world;
  world.Add(std::make_shared<Sphere>(Point3{0, 0, -1}, 0.5f));
  world.Add(std::make_shared<Sphere>(Point3{0, -100.5, -1}, 100.0f));

  Image img = cam.Render(world);
  img.Save("result.png");
}
