#include "utils.hpp"

#include <random>

namespace {

thread_local std::mt19937 gen(std::random_device{}());

}  // namespace

float random_float(float min, float max) {
  std::uniform_real_distribution<float> float_dist(min, max);
  return float_dist(gen);
}

int random_int(int min, int max) {
  std::uniform_int_distribution<int> int_dist(min, max);
  return int_dist(gen);
}

Vec3 random_vec3(float min, float max) {
  return Vec3{random_float(min, max), random_float(min, max),
              random_float(min, max)};
}

Vec3 random_unit_vec3() {
  // TODO: find a better solution
  do {
    Vec3 v = random_vec3(-1.0f, 1.0f);
    float lensq = v.length_squared();
    if (1e-20 < lensq && lensq <= 1.0f) return v / std::sqrt(lensq);
  } while (true);
}

Vec3 random_unit_vec3_on_hemisphere(const Vec3& normal) {
  Vec3 unit_vec = random_unit_vec3();

  if (dot(unit_vec, normal) > 0.0f) {
    return unit_vec;
  }
  return -unit_vec;
}

Vec3 random_unit_vec3_on_disk() {
  // TODO: find a better solution
  do {
    Vec3 p{random_float(-1.0f, 1.0f), random_float(-1.0f, 1.0f), 0.0f};
    if (p.length_squared() < 1.0f) return p;
  } while (true);
}
