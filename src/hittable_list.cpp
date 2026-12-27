#include "hittable_list.hpp"

bool HittableList::Hit(const Ray& ray, float ray_tmin, float ray_tmax,
                       HitRecord& rec) const {
  bool hit_anything = false;

  HitRecord tmp_hit;
  float closest_so_far = ray_tmax;
  for (const auto& obj : objects) {
    if (obj->Hit(ray, ray_tmin, closest_so_far, tmp_hit)) {
      hit_anything = true;
      closest_so_far = tmp_hit.t;
      rec = tmp_hit;
    }
  }
  return hit_anything;
}
