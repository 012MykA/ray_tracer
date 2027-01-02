#pragma once

#include <memory>
#include <vector>

#include "hittable.hpp"

class HittableList final : public Hittable {
 public:
  std::vector<std::shared_ptr<Hittable>> objects;

  HittableList() = default;
  HittableList(std::shared_ptr<Hittable> obj) { Add(obj); }

  void Add(std::shared_ptr<Hittable> obj);
  void Clear();

  bool Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const override;

  AABB BoundingBox() const override;

 private:
  AABB m_Box = AABB::empty;
};
