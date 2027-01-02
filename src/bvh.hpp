#pragma once

#include <memory>

#include "hittable.hpp"
#include "hittable_list.hpp"

class BVHNode : public Hittable {
 public:
  BVHNode(HittableList world);
  BVHNode(std::vector<std::shared_ptr<Hittable>>& objects, size_t start,
          size_t end);

  bool Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const override;

  AABB BoundingBox() const override;

 private:
  static bool box_compare(const std::shared_ptr<Hittable>& a,
                          const std::shared_ptr<Hittable>& b, int axis_index);

  static bool box_x_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b);

  static bool box_z_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b);

  static bool box_y_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b);

 private:
  std::shared_ptr<Hittable> m_Left;
  std::shared_ptr<Hittable> m_Right;
  AABB m_Box;
};
