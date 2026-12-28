#pragma once

#include <limits>

struct Interval {
  float min = std::numeric_limits<float>::min();
  float max = std::numeric_limits<float>::max();

  Interval() = default;
  Interval(float mn, float mx) : min{mn}, max{mx} {}

  float Size() const { return max - min; }

  bool Contains(float value) const { return min <= value && value <= max; }

  bool Surrounds(float value) const { return min < value && value < max; }
};
