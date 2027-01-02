#pragma once

#include "dielectric.hpp"
#include "emissive.hpp"
#include "hittable_list.hpp"
#include "lambertian.hpp"
#include "metal.hpp"
#include "sphere.hpp"
#include "utils.hpp"

inline void SetupRTWeekendScene(HittableList& world) {
  auto ground_material = std::make_shared<Lambertian>(Color(0.5f));
  world.Add(
      std::make_shared<Sphere>(Point3(0, -1000, 0), 1000.0f, ground_material));

  for (int a = -11; a < 11; a++) {
    for (int b = -11; b < 11; b++) {
      auto choose_mat = random_float();
      Point3 center(a + 0.9f * random_float(), 0.2f, b + 0.9f * random_float());

      if ((center - Point3(4, 0.2f, 0)).length() > 0.9) {
        std::shared_ptr<Material> sphere_material;
        if (choose_mat < 0.25f) {
          // diffuse
          auto albedo = random_vec3() * random_vec3();
          sphere_material = std::make_shared<Lambertian>(albedo);
        } else if (choose_mat < 0.5f) {
          // metal
          auto albedo = random_vec3() * random_vec3();
          auto fuzz = random_float(0, 0.5f);
          sphere_material = std::make_shared<Metal>(albedo, fuzz);
        } else if (choose_mat < 0.75f) {
          // glass
          sphere_material = std::make_shared<Dielectric>(1.5f);
        } else {
          // emissive
          Color color = random_vec3() * random_vec3();
          float intensity = random_float(1.0f, 10.0f);
          sphere_material = std::make_shared<Emissive>(color, intensity);
        }
        world.Add(std::make_shared<Sphere>(center, 0.2f, sphere_material));
      }
    }
  }

  auto material1 = std::make_shared<Dielectric>(1.5f);
  world.Add(std::make_shared<Sphere>(Point3(0, 1, 0), 1.0f, material1));

  auto material2 = std::make_shared<Lambertian>(Color(0.4, 0.2, 0.1));
  world.Add(std::make_shared<Sphere>(Point3(-4, 1, 0), 1.0f, material2));

  auto material3 = std::make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0f);
  world.Add(std::make_shared<Sphere>(Point3(4, 1, 0), 1.0f, material3));
}
