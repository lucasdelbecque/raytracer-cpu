#pragma once

#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
#include "hittable.h"
#include "material.h"
#include "color.h"

class camera {
public:
    // --- Public settings (set before calling render) ---
    double aspect_ratio      = 16.0 / 9.0;
    int    image_width       = 800;
    int    samples_per_pixel = 100;   // anti-aliasing samples
    int    max_depth         = 50;    // max ray bounces

    double vfov     = 20.0;                  // vertical field of view (degrees)
    point3 lookfrom = point3(13, 2, 3);
    point3 lookat   = point3(0, 0, 0);
    vec3   vup      = vec3(0, 1, 0);

    double defocus_angle = 0.6;   // aperture cone half-angle (0 = pinhole)
    double focus_dist    = 10.0;  // distance to the plane of perfect focus

    // --- Render to stdout as PPM (multithreaded) ---
    void render(const hittable& world) {
        init();

        // One color per pixel, filled by worker threads
        std::vector<color> framebuffer(image_width * image_height, color(0, 0, 0));

        unsigned int num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) num_threads = 4;

        // Atomic row counter: each thread grabs the next unrendered scanline
        std::atomic<int> next_row(0);
        std::atomic<int> rows_done(0);

        auto worker = [&]() {
            while (true) {
                int j = next_row.fetch_add(1, std::memory_order_relaxed);
                if (j >= image_height) break;

                for (int i = 0; i < image_width; ++i) {
                    color pixel(0, 0, 0);
                    for (int s = 0; s < samples_per_pixel; ++s)
                        pixel += ray_color(get_ray(i, j), max_depth, world);
                    framebuffer[j * image_width + i] = pixel_scale * pixel;
                }

                int done = rows_done.fetch_add(1, std::memory_order_relaxed) + 1;
                std::clog << "\rScanlines remaining: " << (image_height - done) << "  " << std::flush;
            }
        };

        std::clog << "Rendering with " << num_threads << " threads...\n";
        std::vector<std::thread> threads;
        threads.reserve(num_threads);
        for (unsigned int t = 0; t < num_threads; ++t)
            threads.emplace_back(worker);
        for (auto& t : threads)
            t.join();

        // Write PPM after all threads are done
        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
        for (const auto& px : framebuffer)
            write_color(std::cout, px);

        std::clog << "\rDone.                        \n";
    }

private:
    int    image_height;
    double pixel_scale;   // = 1 / samples_per_pixel
    point3 cam_center;
    point3 pixel00_loc;
    vec3   pixel_delta_u, pixel_delta_v;
    vec3   u, v, w;              // camera basis
    vec3   defocus_disk_u, defocus_disk_v;

    void init() {
        image_height = std::max(1, static_cast<int>(image_width / aspect_ratio));
        pixel_scale  = 1.0 / samples_per_pixel;
        cam_center   = lookfrom;

        // Viewport dimensions
        double theta          = degrees_to_radians(vfov);
        double half_height    = std::tan(theta / 2.0);
        double viewport_h     = 2.0 * half_height * focus_dist;
        double viewport_w     = viewport_h * (static_cast<double>(image_width) / image_height);

        // Orthonormal camera basis
        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        // Viewport edge vectors
        vec3 vp_u = viewport_w * u;
        vec3 vp_v = viewport_h * -v;

        pixel_delta_u = vp_u / image_width;
        pixel_delta_v = vp_v / image_height;

        // Upper-left pixel center
        point3 vp_upper_left = cam_center - (focus_dist * w) - vp_u/2 - vp_v/2;
        pixel00_loc = vp_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        // Defocus disk (simulates aperture)
        double defocus_r = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2.0));
        defocus_disk_u   = u * defocus_r;
        defocus_disk_v   = v * defocus_r;
    }

    ray get_ray(int i, int j) const {
        // Jittered sample within the pixel
        vec3 offset       = vec3(random_double() - 0.5, random_double() - 0.5, 0);
        point3 pixel_sample = pixel00_loc
                            + ((i + offset.x()) * pixel_delta_u)
                            + ((j + offset.y()) * pixel_delta_v);

        // Depth-of-field: sample origin on defocus disk
        point3 ray_origin = (defocus_angle <= 0.0) ? cam_center : defocus_disk_sample();
        return ray(ray_origin, pixel_sample - ray_origin);
    }

    point3 defocus_disk_sample() const {
        vec3 p = random_in_unit_disk();
        return cam_center + p[0] * defocus_disk_u + p[1] * defocus_disk_v;
    }

    color ray_color(const ray& r, int depth, const hittable& world) const {
        if (depth <= 0) return color(0, 0, 0); // absorbed

        hit_record rec;
        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray   scattered;
            color attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered))
                return attenuation * ray_color(scattered, depth - 1, world);
            return color(0, 0, 0);
        }

        // Sky gradient: white -> light blue
        vec3 unit_dir = unit_vector(r.direction());
        double t      = 0.5 * (unit_dir.y() + 1.0);
        return (1.0 - t) * color(1.0, 1.0, 1.0) + t * color(0.5, 0.7, 1.0);
    }
};
