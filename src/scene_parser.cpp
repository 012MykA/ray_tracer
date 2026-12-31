#include "scene_parser.hpp"

#include <fstream>
#include <iostream>
#include <map>
#include <nlohmann/json.hpp>
#include <string>

#include "dielectric.hpp"
#include "lambertian.hpp"
#include "metal.hpp"
#include "sphere.hpp"

using nlohmann::json;

inline void from_json(const nlohmann::json& j, Vec3& v) {
  v.x = j.at(0).get<float>();
  v.y = j.at(1).get<float>();
  v.z = j.at(2).get<float>();
}

bool ParseScene(const std::filesystem::path& filename, HittableList& world) {
  try {
    std::ifstream f(filename);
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
    return false;
  }

  return true;
}

bool ParseCamera(const std::filesystem::path& filename, Camera& cam) {
  try {
    std::ifstream f(filename);
    json data = json::parse(f);

    cam.image_width = data.value("image_width", cam.image_width);
    cam.image_height = data.value("image_height", cam.image_height);

    cam.look_from = data.value("look_from", cam.look_from);
    cam.look_at = data.value("look_at", cam.look_at);
    cam.fov = data.value("fov", cam.fov);

    cam.samples_per_pixel =
        data.value("samples_per_pixel", cam.samples_per_pixel);
    cam.max_depth = data.value("max_depth", cam.max_depth);

  } catch (const std::exception& e) {
    std::cout << "Parse error: " << e.what() << std::endl;
    return false;
  }

  return true;
}
