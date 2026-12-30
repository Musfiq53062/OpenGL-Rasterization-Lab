#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <vector>

namespace raster {
struct Point {
    int x, y;
    friend bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    friend bool operator!=(Point a, Point b) { return !(a == b); }
};
using Pixels = std::vector<Point>;
inline constexpr int coordinate_limit = 10000;
inline void validate(Point p) {
    if (p.x < -coordinate_limit || p.x > coordinate_limit ||
        p.y < -coordinate_limit || p.y > coordinate_limit)
        throw std::out_of_range("coordinates must be in [-10000, 10000]");
}
// Integer rational samples of the DDA increment: round half away from zero.
// Exact arithmetic avoids accumulating floating-point error at half-pixel ties.
inline int nearest(std::int64_t numerator, std::int64_t denominator) {
    if (denominator <= 0) throw std::invalid_argument("positive denominator required");
    const auto q = numerator / denominator;
    const auto r = numerator % denominator;
    if (2 * std::llabs(r) >= denominator)
        return static_cast<int>(q + (numerator < 0 ? -1 : 1));
    return static_cast<int>(q);
}
inline Pixels dda(Point a, Point b) {
    validate(a); validate(b);
    const int dx = b.x - a.x, dy = b.y - a.y;
    const int steps = std::max(std::abs(dx), std::abs(dy));
    if (!steps) return {a};
    Pixels out; out.reserve(static_cast<std::size_t>(steps + 1));
    for (int i = 0; i <= steps; ++i) {
        out.push_back({nearest(static_cast<std::int64_t>(a.x)*steps + static_cast<std::int64_t>(i)*dx, steps),
                       nearest(static_cast<std::int64_t>(a.y)*steps + static_cast<std::int64_t>(i)*dy, steps)});
    }
    return out;
}
// Generalized midpoint/Bresenham integer decision rule, all octants.
// Canonical direction ensures exact reversal symmetry even on decision ties.
inline Pixels midpoint(Point a, Point b) {
    validate(a); validate(b);
    const bool reverse = a.x > b.x || (a.x == b.x && a.y > b.y);
    if (reverse) std::swap(a,b);
    const int dx=std::abs(b.x-a.x), dy=-std::abs(b.y-a.y);
    const int sx=a.x<b.x?1:-1, sy=a.y<b.y?1:-1;
    int error=dx+dy;
    Pixels out; out.reserve(static_cast<std::size_t>(std::max(dx,-dy)+1));
    for (;;) {
        out.push_back(a);
        if (a==b) break;
        const int twice=2*error;
        if (twice>=dy) {error+=dy; a.x+=sx;}
        if (twice<=dx) {error+=dx; a.y+=sy;}
    }
    if (reverse) std::reverse(out.begin(),out.end());
    return out;
}
struct Viewport { int x,y,size; };
inline Viewport square_viewport(int width, int height) {
    const int w=std::max(0,width), h=std::max(0,height), side=std::min(w,h);
    return {(w-side)/2,(h-side)/2,side};
}
}
