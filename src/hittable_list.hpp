#pragma once

#include <memory>
#include <vector>

#include "hittable.hpp"

class HittableList final : public Hittable {
 public:
  std::vector<std::shared_ptr<Hittable>> objects;

  void Add(std::shared_ptr<Hittable> obj) { objects.push_back(std::move(obj)); }
  void Clear() { objects.clear(); }

  bool Hit(const Ray& ray, float ray_tmin, float ray_tmax,
           HitRecord& rec) const;
};
