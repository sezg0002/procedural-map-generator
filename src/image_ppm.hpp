
#pragma once
#include <vector>
#include <fstream>
#include <stdexcept>
#include <cstdint>

struct RGB {
    uint8_t r, g, b;
};

class ImageRGB {
public:
    ImageRGB(int w, int h) : width_(w), height_(h), pixels_(static_cast<size_t>(w) * h) {}

    int width() const { return width_; }
    int height() const { return height_; }

    RGB& at(int x, int y) { return pixels_[static_cast<size_t>(y) * width_ + x]; }
    const RGB& at(int x, int y) const { return pixels_[static_cast<size_t>(y) * width_ + x]; }

    void clear(RGB c) {
        std::fill(pixels_.begin(), pixels_.end(), c);
    }

    void save_ppm(const std::string& path) const {
        std::ofstream f(path, std::ios::binary);
        if (!f) throw std::runtime_error("Cannot open output file: " + path);
        f << "P6\n" << width_ << " " << height_ << "\n255\n";
        f.write(reinterpret_cast<const char*>(pixels_.data()), static_cast<std::streamsize>(pixels_.size() * sizeof(RGB)));
    }

private:
    int width_;
    int height_;
    std::vector<RGB> pixels_;
};
