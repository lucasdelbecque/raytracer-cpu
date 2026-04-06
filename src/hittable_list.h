#pragma once

#include <memory>
#include <vector>
#include "hittable.h"

class hittable_list : public hittable {
public:
    std::vector<std::shared_ptr<hittable>> objects;

    hittable_list() {}
    hittable_list(std::shared_ptr<hittable> obj) { add(obj); }

    void add(std::shared_ptr<hittable> obj) { objects.push_back(obj); }
    void clear()                            { objects.clear(); }

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        hit_record temp;
        bool hit_anything   = false;
        double closest      = ray_t.max;

        for (const auto& obj : objects) {
            if (obj->hit(r, interval(ray_t.min, closest), temp)) {
                hit_anything = true;
                closest      = temp.t;
                rec          = temp;
            }
        }
        return hit_anything;
    }
};
