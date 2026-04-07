# Ray Tracer CPU — from scratch

A physically-based path tracer written in pure C++17, built from the ground up following the spirit of [_Ray Tracing in One Weekend_](https://raytracing.github.io/).

## Render

![render](output/render.png)

> 1200 × 675 — 500 samples/pixel — depth 50 — 8 threads (Apple M1 Pro)

---

## Features

| Feature | Details |
|---|---|
| **Diffuse (Lambertian)** | Cosine-weighted hemisphere sampling |
| **Metal** | Specular reflection with adjustable fuzz |
| **Dielectric (Glass)** | Snell's law refraction + Schlick approximation |
| **Hollow glass sphere** | Double-shell trick (negative inner radius) |
| **Triangles** | Möller–Trumbore intersection algorithm |
| **Depth of Field** | Thin-lens model with defocus disk sampling |
| **Anti-aliasing** | N samples per pixel with jittered sub-pixel rays |
| **Gamma correction** | √ (gamma 2) applied on output |
| **Multithreading** | Dynamic scanline dispatch via `std::atomic`, `thread_local` RNG |

---

## Architecture

```
src/
├── rtweekend.h      — constants, thread-local RNG
├── vec3.h           — 3D math (dot, cross, reflect, refract, random sampling)
├── ray.h            — Ray struct
├── interval.h       — [min, max] range helper
├── color.h          — gamma-corrected PPM pixel write
├── hittable.h       — Hittable interface + hit_record
├── hittable_list.h  — scene container
├── sphere.h         — sphere (optimised discriminant)
├── triangle.h       — triangle (Möller–Trumbore)
├── material.h       — Lambertian · Metal · Dielectric
├── camera.h         — multithreaded camera + DOF
└── main.cpp         — scene definition
```

---

## Build & Run

**Requirements:** any C++17 compiler (clang / g++), `make`, macOS `sips` for PNG conversion.

```bash
# Compile + render → output/render.ppm
make run

# Compile + render + convert to PNG
make png

# Manual
g++ -std=c++17 -O3 -march=native -pthread -I src -o raytracer src/main.cpp
./raytracer > output/render.ppm
sips -s format png output/render.ppm --out output/render.png
```

---

## How it works

Each pixel accumulates `N` samples. For each sample a ray is cast from the camera's defocus disk through a jittered sub-pixel position into the scene. On intersection the material determines whether the ray scatters (diffuse/metal) or refracts (glass), and the process recurses up to `max_depth` bounces. The final color is the average of all samples, gamma-corrected before output.

Threads compete for scanlines via an atomic counter — no locks, no false sharing, perfectly balanced across all cores.
