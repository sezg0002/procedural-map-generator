
#include <iostream>
#include <string>
#include <cstdlib>
#include "generator.hpp"

static void print_help(const char* argv0) {
    std::cout
        << "Procedural Map Generator (C++)\n"
        << "Usage:\n"
        << "  " << argv0 << " -o output.ppm [--w 1024] [--h 1024] [--seed 42] [--oct 6] [--freq 1.6]\n"
        << "Options:\n"
        << "  -o, --output   Output PPM file path (required)\n"
        << "  --w            Width in pixels (default: 512)\n"
        << "  --h            Height in pixels (default: 512)\n"
        << "  --seed         RNG seed (default: 42)\n"
        << "  --oct          Number of FBM octaves (default: 6)\n"
        << "  --freq         Base frequency (default: 1.6)\n"
        << "  --help         Show this help\n";
}

int main(int argc, char** argv) {
    std::string out_path;
    int width = 512;
    int height = 512;
    unsigned int seed = 42;
    int octaves = 6;
    double base_freq = 1.6;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "-o" || a == "--output") {
            if (i + 1 < argc) out_path = argv[++i];
            else { std::cerr << "Missing value for " << a << "\n"; return 1; }
        } else if (a == "--w") {
            if (i + 1 < argc) width = std::atoi(argv[++i]);
        } else if (a == "--h") {
            if (i + 1 < argc) height = std::atoi(argv[++i]);
        } else if (a == "--seed") {
            if (i + 1 < argc) seed = static_cast<unsigned int>(std::strtoul(argv[++i], nullptr, 10));
        } else if (a == "--oct") {
            if (i + 1 < argc) octaves = std::atoi(argv[++i]);
        } else if (a == "--freq") {
            if (i + 1 < argc) base_freq = std::atof(argv[++i]);
        } else if (a == "--help" || a == "-h") {
            print_help(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown option: " << a << "\\n";
            print_help(argv[0]);
            return 1;
        }
    }

    if (out_path.empty()) {
        print_help(argv[0]);
        return 1;
    }

    try {
        GeneratorConfig cfg;
        cfg.width = width;
        cfg.height = height;
        cfg.seed = seed;
        cfg.octaves = octaves;
        cfg.base_frequency = base_freq;
        MapGenerator gen(cfg);
        ImageRGB image(cfg.width, cfg.height);
        gen.generate(image);
        image.save_ppm(out_path);
        std::cout << "Saved map to " << out_path << "\\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\\n";
        return 1;
    }
    return 0;
}
