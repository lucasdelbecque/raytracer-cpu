#pragma once

#include <cmath>
#include "hittable.h"
#include "material.h"

// Möller–Trumbore ray-triangle intersection
class triangle : public hittable {
public:
    triangle(const point3& v0, const point3& v1, const point3& v2,
             std::shared_ptr<material> mat)
        : v0(v0), v1(v1), v2(v2), mat(mat)
    {
        normal = unit_vector(cross(v1 - v0, v2 - v0));
    }

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        constexpr double eps = 1e-8;

        vec3   edge1 = v1 - v0;
        vec3   edge2 = v2 - v0;
        vec3   h     = cross(r.direction(), edge2);
        double a     = dot(edge1, h);

        if (std::fabs(a) < eps) return false; // parallel

        double f = 1.0 / a;
        vec3   s = r.origin() - v0;
        double u = f * dot(s, h);
        if (u < 0.0 || u > 1.0) return false;

        vec3   q = cross(s, edge1);
        double v = f * dot(r.direction(), q);
        if (v < 0.0 || u + v > 1.0) return false;

        double t = f * dot(edge2, q);
        if (!ray_t.surrounds(t)) return false;

        rec.t = t;
        rec.p = r.at(t);
        rec.set_face_normal(r, normal);
        rec.mat = mat;
        return true;
    }

private:
    point3 v0, v1, v2;
    vec3   normal;
    std::shared_ptr<material> mat;
};
