#include "hittable_list.hpp"

bool HittableList::Hit(const Ray& ray, Interval ray_t, HitRecord& rec) const {
  bool hit_anything = false;

  HitRecord tmp_hit;
  float closest_so_far = ray_t.max;
  for (const auto& obj : objects) {
    if (obj->Hit(ray, Interval{ray_t.min, closest_so_far}, tmp_hit)) {
      hit_anything = true;
      closest_so_far = tmp_hit.t;
      rec = tmp_hit;
    }
  }
  return hit_anything;
}
