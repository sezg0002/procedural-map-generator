
#pragma once
#include <cstdint>
#include "image_ppm.hpp"

// Very small biome palette for demonstration
// Thresholds are based on height [0..1] and moisture [0..1]
inline RGB color_for(double height, double moisture) {
    // Water
    if (height < 0.42) {
        // shallow vs deep
        if (height < 0.30) return RGB{  8,  34,  66}; // deep ocean
        else               return RGB{  23, 78, 120}; // shallow
    }

    // Beach
    if (height < 0.46) return RGB{ 230, 210, 140 };

    // Land biomes depend on moisture
    if (height < 0.60) {
        if (moisture < 0.3)  return RGB{ 194, 178, 128}; // dry grassland
        if (moisture < 0.6)  return RGB{  80, 140,  90}; // temperate grass
        return RGB{  34, 120,  60};                      // lush
    }

    if (height < 0.75) {
        if (moisture < 0.3)  return RGB{ 160, 140, 100}; // scrub
        if (moisture < 0.6)  return RGB{  70, 100,  60}; // forest
        return RGB{  50,  90,  60};                      // dense forest
    }

    // Mountains
    if (height < 0.88) return RGB{ 120, 110, 110 };
    return RGB{ 240, 240, 240 }; // snow
}
