#include <iostream>
#include <vector>

#include "image.hpp"

int main() {
  float aspect_ratio = 16.0 / 9.0;
  uint32_t img_height = 720;
  uint32_t img_width = img_height * aspect_ratio;

  std::cout << "Resolution: " << img_width << 'x' << img_height << '\n';

  Vec3 camera_center{0, 0, 0};
  float focal_length = 1.0f;

  Image img{img_width, img_height};
  for (uint32_t y = 0; y < img_height; ++y) {
    for (uint32_t x = 0; x < img_width; ++x) {
      img.SetPixel(x, y, Color(0));
    }
  }

  img.Save("result.png");
}
