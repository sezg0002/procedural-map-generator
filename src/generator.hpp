
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <stdexcept>
#include "noise.hpp"
#include "image_ppm.hpp"
#include "biome.hpp"

struct GeneratorConfig {
    int width = 512;
    int height = 512;
    unsigned int seed = 42;
    int octaves = 6;
    double base_frequency = 1.6;
};

class MapGenerator {
public:
    explicit MapGenerator(const GeneratorConfig& cfg)
        : cfg_(cfg), height_noise_(cfg.seed), moisture_noise_(cfg.seed * 7919u + 17u) {}

    void generate(ImageRGB& out) const {
        if (out.width() != cfg_.width || out.height() != cfg_.height)
            throw std::runtime_error("Image size does not match config");

        // Create height and moisture fields
        std::vector<double> heightf(static_cast<size_t>(cfg_.width) * cfg_.height);
        std::vector<double> moistf (heightf.size());

        // Generate normalized noise maps with radial falloff to create "island" shapes
        for (int y = 0; y < cfg_.height; ++y) {
            for (int x = 0; x < cfg_.width; ++x) {
                double nx = static_cast<double>(x) / static_cast<double>(cfg_.width);
                double ny = static_cast<double>(y) / static_cast<double>(cfg_.height);

                // Map to [-1,1] space
                double sx = nx * 2.0 - 1.0;
                double sy = ny * 2.0 - 1.0;
                double r = std::sqrt(sx * sx + sy * sy);

                double h = height_noise_.fbm(nx, ny, cfg_.octaves, cfg_.base_frequency);
                // Normalize h from roughly [-1,1] to [0,1]
                h = h * 0.5 + 0.5;

                // Island falloff: push edges down
                double falloff = std::clamp(1.0 - r, 0.0, 1.0);
                h = h * 0.85 + falloff * 0.40 - 0.15; // tune for nicer coasts
                h = std::clamp(h, 0.0, 1.0);

                double m = moisture_noise_.fbm(nx + 100.0, ny - 100.0, 5, cfg_.base_frequency * 0.8);
                m = std::clamp(m * 0.5 + 0.5, 0.0, 1.0);

                heightf[static_cast<size_t>(y) * cfg_.width + x] = h;
                moistf [static_cast<size_t>(y) * cfg_.width + x] = m;
            }
        }

        // Paint to image
        for (int y = 0; y < cfg_.height; ++y) {
            for (int x = 0; x < cfg_.width; ++x) {
                size_t idx = static_cast<size_t>(y) * cfg_.width + x;
                double h = heightf[idx];
                double m = moistf[idx];
                out.at(x, y) = color_for(h, m);
            }
        }
    }

private:
    GeneratorConfig cfg_;
    Perlin2D height_noise_;
    Perlin2D moisture_noise_;
};
