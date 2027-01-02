#include "bvh.hpp"

#include <algorithm>
#include <iostream>

#include "utils.hpp"

BVHNode::BVHNode(HittableList world)
    : BVHNode(world.objects, 0, world.objects.size()) {
  std::cout << "Building BVH for " << world.objects.size() << " objects"
            << std::endl;
}

BVHNode::BVHNode(std::vector<std::shared_ptr<Hittable>>& objects, size_t start,
                 size_t end) {
  m_Box = AABB::empty;
  for (size_t i = start; i < end; ++i)
    m_Box = AABB(m_Box, objects[i]->BoundingBox());

  int axis = m_Box.LongestAxis();
  auto comparator = (axis == 0)   ? box_x_compare
                    : (axis == 1) ? box_y_compare
                                  : box_z_compare;

  size_t obj_cnt = end - start;
  if (obj_cnt == 1) {
    m_Left = m_Right = objects[start];
  } else if (obj_cnt == 2) {
    m_Left = objects[start];
    m_Right = objects[start + 1];
  } else {
    std::ranges::sort(objects.begin() + start, objects.begin() + end,
                      comparator);

    size_t mid = start + obj_cnt / 2;
    m_Left = std::make_shared<BVHNode>(objects, start, mid);
    m_Right = std::make_shared<BVHNode>(objects, mid, end);
  }
}

bool BVHNode::Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const {
  if (!m_Box.Hit(ray, ray_t)) return false;

  bool hit_left = m_Left->Hit(ray, ray_t, rec);
  bool hit_right =
      m_Right->Hit(ray, hit_left ? Interval{ray_t.min, rec.t} : ray_t, rec);

  return hit_left || hit_right;
}

AABB BVHNode::BoundingBox() const { return m_Box; }

bool BVHNode::box_compare(const std::shared_ptr<Hittable>& a,
                          const std::shared_ptr<Hittable>& b, int axis_index) {
  Interval a_axis_interval = a->BoundingBox().AxisInterval(axis_index);
  Interval b_axis_interval = b->BoundingBox().AxisInterval(axis_index);
  return a_axis_interval.min < b_axis_interval.min;
}

bool BVHNode::box_x_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b) {
  return box_compare(a, b, 0);
}

bool BVHNode::box_y_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b) {
  return box_compare(a, b, 1);
}

bool BVHNode::box_z_compare(const std::shared_ptr<Hittable>& a,
                            const std::shared_ptr<Hittable>& b) {
  return box_compare(a, b, 2);
}
