#include "utils.hpp"

#include <random>

namespace {

thread_local std::mt19937 gen(std::random_device{}());

}  // namespace

float random_float(float min, float max) {
  std::uniform_real_distribution<float> float_dist(min, max);
  return float_dist(gen);
}
