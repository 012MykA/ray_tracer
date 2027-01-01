#pragma once

#include <algorithm>
#include <limits>

struct Interval {
  float min = -std::numeric_limits<float>::max();
  float max = std::numeric_limits<float>::max();

  Interval() = default;
  Interval(float mn, float mx) : min{mn}, max{mx} {}
  Interval(const Interval& a, const Interval& b)
      : min(std::min(a.min, b.min)), max(std::max(a.max, b.max)) {}

  float Size() const { return max - min; }

  bool Contains(float x) const { return min <= x && x <= max; }

  bool Surrounds(float x) const { return min < x && x < max; }
};
