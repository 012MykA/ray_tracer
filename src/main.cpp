#include <stb_image_write.h>

#include <iostream>
#include <vector>

#include "image.hpp"

int main() {
  float aspect_ratio = 16.0 / 9.0;
  uint32_t img_height = 1440;
  uint32_t img_width = img_height * aspect_ratio;
  std::cout << "Aspect ratio: " << aspect_ratio << '\n';
  std::cout << "Resolution: " << img_width << 'x' << img_height << '\n';

  Image img{img_width, img_height};
  for (uint32_t y = 0; y < img_height; ++y) {
    for (uint32_t x = 0; x < img_width; ++x) {
      img.SetPixel(x, y, Color(128, 128, 128));
    }
  }

  img.Save("result.png");
}
