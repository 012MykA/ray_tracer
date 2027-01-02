#pragma once

#include <algorithm>
#include <limits>

struct Interval {
  float min = -std::numeric_limits<float>::max();
  float max = std::numeric_limits<float>::max();

  Interval() = default;
  constexpr Interval(float mn, float mx) : min{mn}, max{mx} {}
  Interval(const Interval& a, const Interval& b)
      : min(std::min(a.min, b.min)), max(std::max(a.max, b.max)) {}

  static const Interval empty;
  static const Interval universe;

  float Size() const { return max - min; }

  bool Contains(float x) const { return min <= x && x <= max; }

  bool Surrounds(float x) const { return min < x && x < max; }
};

inline constexpr Interval Interval::empty{std::numeric_limits<float>::max(),
                                          -std::numeric_limits<float>::max()};

inline constexpr Interval Interval::universe{-std::numeric_limits<float>::max(),
                                             std::numeric_limits<float>::max()};
