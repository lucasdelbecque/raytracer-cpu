#include "rtweekend.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "triangle.h"
#include "material.h"

// -----------------------------------------------------------------------
//  Scene: large ground + random small spheres + 3 showcase spheres
//         + a red tetrahedron (triangles) to the left of center
// -----------------------------------------------------------------------
hittable_list build_scene() {
    hittable_list world;

    // Ground
    auto mat_ground = std::make_shared<lambertian>(color(0.48, 0.46, 0.42));
    world.add(std::make_shared<sphere>(point3(0, -1000, 0), 1000, mat_ground));

    // Random small spheres
    for (int a = -7; a < 7; ++a) {
        for (int b = -7; b < 7; ++b) {
            double choose = random_double();
            point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<material> mat;
                if (choose < 0.65) {
                    // Diffuse
                    auto albedo = color::random() * color::random();
                    mat = std::make_shared<lambertian>(albedo);
                } else if (choose < 0.88) {
                    // Metal
                    auto albedo = color::random(0.5, 1.0);
                    double fuzz = random_double(0.0, 0.4);
                    mat = std::make_shared<metal>(albedo, fuzz);
                } else {
                    // Glass
                    mat = std::make_shared<dielectric>(1.5);
                }
                world.add(std::make_shared<sphere>(center, 0.2, mat));
            }
        }
    }

    // --- Three showcase spheres ---
    // Glass bubble (hollow: outer + inner negative-radius shell)
    auto mat_glass = std::make_shared<dielectric>(1.5);
    world.add(std::make_shared<sphere>(point3(0, 1, 0),  1.0, mat_glass));
    world.add(std::make_shared<sphere>(point3(0, 1, 0), -0.85, mat_glass)); // inner shell

    // Matte brown
    auto mat_matte = std::make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(std::make_shared<sphere>(point3(-4, 1, 0), 1.0, mat_matte));

    // Mirror metal
    auto mat_metal = std::make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(std::make_shared<sphere>(point3(4, 1, 0), 1.0, mat_metal));

    // --- Red tetrahedron made of triangles ---
    auto mat_red = std::make_shared<lambertian>(color(0.85, 0.15, 0.15));
    point3 apex (-2.0, 2.6, -1.5);
    point3 base0(-3.2, 0.01, -2.8);
    point3 base1(-0.8, 0.01, -2.8);
    point3 base2(-2.0, 0.01, -0.8);

    world.add(std::make_shared<triangle>(apex,  base0, base1, mat_red)); // front face
    world.add(std::make_shared<triangle>(apex,  base1, base2, mat_red)); // right face
    world.add(std::make_shared<triangle>(apex,  base2, base0, mat_red)); // left face
    world.add(std::make_shared<triangle>(base0, base2, base1, mat_red)); // floor cap

    return world;
}

int main() {
    auto world = build_scene();

    camera cam;
    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 1200;
    cam.samples_per_pixel = 500;
    cam.max_depth         = 50;

    cam.vfov     = 20.0;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat   = point3(0, 0, 0);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.6;   // aperture
    cam.focus_dist    = 10.0;  // focal plane

    cam.render(world);
    return 0;
}
