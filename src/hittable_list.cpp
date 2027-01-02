#include "hittable_list.hpp"

void HittableList::Add(std::shared_ptr<Hittable> obj) {
  m_Box = AABB(m_Box, obj->BoundingBox());
  m_Objects.push_back(std::move(obj));
}

void HittableList::Clear() {
  m_Objects.clear();
  m_Box = AABB::empty;
}

bool HittableList::Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const {
  bool hit_anything = false;

  HitRecord tmp_hit;
  float closest_so_far = ray_t.max;
  for (const auto& obj : m_Objects) {
    if (obj->Hit(ray, Interval{ray_t.min, closest_so_far}, tmp_hit)) {
      hit_anything = true;
      closest_so_far = tmp_hit.t;
      rec = tmp_hit;
    }
  }
  return hit_anything;
}

AABB HittableList::BoundingBox() const { return m_Box; }
