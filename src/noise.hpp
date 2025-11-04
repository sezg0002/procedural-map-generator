
#pragma once
#include <array>
#include <vector>
#include <random>
#include <numeric>
#include <algorithm>
#include <cmath>

// Simple Perlin noise (2D) with FBM
class Perlin2D {
public:
    explicit Perlin2D(unsigned int seed = 42) {
        p.resize(256);
        std::iota(p.begin(), p.end(), 0);
        std::mt19937 rng(seed);
        std::shuffle(p.begin(), p.end(), rng);
        // Duplicate the permutation vector
        p.insert(p.end(), p.begin(), p.end());
    }

    // Perlin noise in [ -1 , 1 ]
    double noise(double x, double y) const {
        int X = static_cast<int>(std::floor(x)) & 255;
        int Y = static_cast<int>(std::floor(y)) & 255;

        x -= std::floor(x);
        y -= std::floor(y);

        double u = fade(x);
        double v = fade(y);

        int aa = p[p[X] + Y];
        int ab = p[p[X] + Y + 1];
        int ba = p[p[X + 1] + Y];
        int bb = p[p[X + 1] + Y + 1];

        double res = lerp(v,
            lerp(u, grad(aa, x, y), grad(ba, x - 1, y)),
            lerp(u, grad(ab, x, y - 1), grad(bb, x - 1, y - 1))
        );
        return res;
    }

    // Fractal Brownian Motion: sum of octaves
    double fbm(double x, double y, int octaves, double base_freq = 1.6, double lacunarity = 2.0, double gain = 0.5) const {
        double amp = 0.5;
        double freq = base_freq;
        double sum = 0.0;
        for (int i = 0; i < octaves; ++i) {
            sum += amp * noise(x * freq, y * freq);
            freq *= lacunarity;
            amp *= gain;
        }
        return sum; // in approx [-1,1] scaled by amplitudes
    }

private:
    std::vector<int> p;

    static double fade(double t) { return t * t * t * (t * (t * 6 - 15) + 10); }
    static double lerp(double t, double a, double b) { return a + t * (b - a); }

    static double grad(int hash, double x, double y) {
        // Convert low 4 bits of hash code into 12 gradient directions
        int h = hash & 7; // 8 directions
        double u = h < 4 ? x : y;
        double v = h < 4 ? y : x;
        return ((h & 1) ? -u : u) + ((h & 2) ? -2.0 * v : 2.0 * v) * 0.5;
    }
};
