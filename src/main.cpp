#include <fstream>
#include <iostream>
#include <map>
#include <nlohmann/json.hpp>
#include <string>

#include "camera.hpp"
#include "dielectric.hpp"
#include "hittable_list.hpp"
#include "lambertian.hpp"
#include "material.hpp"
#include "metal.hpp"
#include "sphere.hpp"

using nlohmann::json;

inline void from_json(const nlohmann::json& j, Vec3& v) {
  v.x = j.at(0).get<float>();
  v.y = j.at(1).get<float>();
  v.z = j.at(2).get<float>();
}

namespace {
constexpr float aspect_ratio = 16.0f / 9.0f;
constexpr uint32_t image_height = 1080;
constexpr auto image_width = static_cast<uint32_t>(image_height * aspect_ratio);
}  // namespace

int main() {
  HittableList world;

  try {
    std::ifstream f("config/scene.json");
    json data = json::parse(f);

    std::map<std::string, std::shared_ptr<Material>> mat_map;
    for (const auto& item : data.at("materials")) {
      std::string name = item.at("name");
      std::string type = item.at("type");

      if (type == "lambertian") {
        Color albedo = item.at("albedo");
        mat_map[name] = std::make_shared<Lambertian>(albedo);
      } else if (type == "metal") {
        Color albedo = item.at("albedo");
        float fuzz = item.value("fuzz", 0.0f);
        mat_map[name] = std::make_shared<Metal>(albedo, fuzz);
      } else if (type == "dielectric") {
        float ior = item.at("ior");
        mat_map[name] = std::make_shared<Dielectric>(ior);
      }
    }

    for (const auto& item : data.at("objects")) {
      std::string type = item.at("type");
      if (type == "sphere") {
        Point3 center = item.at("center");
        float radius = item.at("radius");
        std::string mat_name = item.at("material");
        world.Add(
            std::make_shared<Sphere>(center, radius, mat_map.at(mat_name)));
      }
    }
  } catch (const std::exception& e) {
    std::cout << "Parse error: " << e.what() << std::endl;
  }

  Camera cam{image_width, image_height};

  Image img = cam.Render(world);
  img.Save("result.png");
}
