#pragma once

#include <iostream>
#include "vec3.h"
#include "interval.h"

using color = vec3;

inline void write_color(std::ostream& out, const color& pixel_color) {
    // Gamma-correct for gamma = 2 (sqrt)
    auto r = pixel_color.x() > 0 ? std::sqrt(pixel_color.x()) : 0.0;
    auto g = pixel_color.y() > 0 ? std::sqrt(pixel_color.y()) : 0.0;
    auto b = pixel_color.z() > 0 ? std::sqrt(pixel_color.z()) : 0.0;

    static const interval intensity(0.0, 0.999);
    out << static_cast<int>(256 * intensity.clamp(r)) << ' '
        << static_cast<int>(256 * intensity.clamp(g)) << ' '
        << static_cast<int>(256 * intensity.clamp(b)) << '\n';
}
