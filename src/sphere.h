#pragma once

#include <cmath>
#include "hittable.h"
#include "material.h"

class sphere : public hittable {
public:
    sphere(const point3& center, double radius, std::shared_ptr<material> mat)
        : center(center), radius(std::fmax(0.0, radius)), mat(mat) {}

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        vec3   oc  = center - r.origin();
        double a   = r.direction().length_squared();
        double h   = dot(r.direction(), oc);       // = b / -2
        double c   = oc.length_squared() - radius * radius;
        double disc = h*h - a*c;

        if (disc < 0) return false;

        double sqrtd = std::sqrt(disc);
        double root  = (h - sqrtd) / a;
        if (!ray_t.surrounds(root)) {
            root = (h + sqrtd) / a;
            if (!ray_t.surrounds(root)) return false;
        }

        rec.t = root;
        rec.p = r.at(rec.t);
        rec.set_face_normal(r, (rec.p - center) / radius);
        rec.mat = mat;
        return true;
    }

private:
    point3 center;
    double radius;
    std::shared_ptr<material> mat;
};
