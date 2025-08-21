#pragma once

#include <cstdint>
#include <algorithm>

class Color {
private:
    uint8_t r, g, b;

public:
    Color(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0)
        : r(r), g(g), b(b) {}

    ~Color() = default;

    uint8_t getR() const { return r; }
    uint8_t getG() const { return g; }
    uint8_t getB() const { return b; }

    Color operator+(const Color& c) const {
        return Color(r + c.r, g + c.g, b + c.b);
    }

    Color operator*(float scalar) const {
        return Color(static_cast<uint8_t>(r * scalar), 
                     static_cast<uint8_t>(g * scalar), 
                     static_cast<uint8_t>(b * scalar));
    }

    void clamp() {
        r = std::min(std::max(r, static_cast<uint8_t>(0)), static_cast<uint8_t>(255));
        g = std::min(std::max(g, static_cast<uint8_t>(0)), static_cast<uint8_t>(255));
        b = std::min(std::max(b, static_cast<uint8_t>(0)), static_cast<uint8_t>(255));
    }
};
