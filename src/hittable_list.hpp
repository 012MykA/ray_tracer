#pragma once

#include <memory>
#include <vector>

#include "hittable.hpp"

class HittableList final : public Hittable {
 public:
  void Add(std::shared_ptr<Hittable> obj);
  void Clear();

  bool Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const override;

  AABB BoundingBox() const override;

 private:
  std::vector<std::shared_ptr<Hittable>> m_Objects;
  AABB m_Box = AABB::empty;
};
