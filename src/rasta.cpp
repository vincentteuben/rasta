#include "rasta.h"
#include <cstdlib>
#include <algorithm>
#include <cmath>

Rasta::Rasta(Display& display) : display_(display)
{
}

void Rasta::set_pixel(int x, int y, std::uint32_t color)
{
    display_.set_pixel(x, y, color);
}

void Rasta::line(int x1, int y1, int x2, int y2, std::uint32_t color)
{
    const int dx = std::abs(x2 - x1);
    const int sx = x1 < x2 ? 1 : -1;
    const int dy = -std::abs(y2 - y1);
    const int sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    for (;;)
    {
        display_.set_pixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        const int e2 = err * 2;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

namespace
{
uint32_t mix(uint32_t dst, uint32_t src, unsigned coverage)
{
    return (dst * (64 - coverage) + src * coverage + 32) / 64;
}

uint32_t blend(Display::PixelFormat pf, uint32_t dst, uint32_t src, unsigned coverage)
{
    using F = Display::PixelFormat;
    switch (pf)
    {
        case F::BPP1:
        case F::BPP2:
        case F::BPP4:
        case F::BPP8:
        {
            const uint32_t mask = (1u << unsigned(pf)) - 1;
            return mix(dst & mask, src & mask, coverage);
        }
        case F::RGB565:
            return (mix((dst >> 11) & 31, (src >> 11) & 31, coverage) << 11)
                 | (mix((dst >> 5) & 63, (src >> 5) & 63, coverage) << 5)
                 | mix(dst & 31, src & 31, coverage);
        case F::RGB888:
            return (mix((dst >> 16) & 255, (src >> 16) & 255, coverage) << 16)
                 | (mix((dst >> 8) & 255, (src >> 8) & 255, coverage) << 8)
                 | mix(dst & 255, src & 255, coverage);
        case F::RGBA8888:
        {
            // Straight-alpha source-over; coverage modulates source alpha.
            const uint32_t sa = (src & 255) * coverage;
            if (!sa) return dst;
            const uint32_t sw = sa * 255;
            const uint32_t dw = (dst & 255) * (64 * 255 - sa);
            const uint32_t total = sw + dw;
            uint32_t result = (total + 8160) / 16320;
            for (unsigned shift = 8; shift <= 24; shift += 8)
            {
                const uint32_t channel = (((src >> shift) & 255) * sw
                    + ((dst >> shift) & 255) * dw + total / 2) / total;
                result |= channel << shift;
            }
            return result;
        }
    }
    return dst;
}
}

void Rasta::line_aa(int x1, int y1, int x2, int y2, uint32_t color)
{
    // One-pixel-wide segment with round caps, sampled on an 8x8 grid.
    // Scan along the dominant axis and visit only nearby pixels.
    const bool steep = std::abs(double(y2) - y1) > std::abs(double(x2) - x1);
    if (steep) { std::swap(x1, y1); std::swap(x2, y2); }
    if (x1 > x2) { std::swap(x1, x2); std::swap(y1, y2); }

    const int width = steep ? display_.get_resolution_y() : display_.get_resolution_x();
    const int height = steep ? display_.get_resolution_x() : display_.get_resolution_y();
    if (width <= 0 || height <= 0) return;

    const double dx = double(x2) - x1;
    const double dy = double(y2) - y1;
    const double length2 = dx * dx + dy * dy;
    const int first = std::max(0, x1);
    const int last = std::min(width - 1, x2);
    for (int x = first; x <= last; ++x)
    {
        const double center = y1 + (dx ? (double(x) - x1) * dy / dx : 0.0);
        const double lo = std::max(0.0, std::floor(center) - 1);
        const double hi = std::min(double(height - 1), std::floor(center) + 2);
        if (lo > hi) continue;
        for (int y = int(lo); y <= int(hi); ++y)
        {
            unsigned coverage = 0;
            for (int sy = 0; sy < 8; ++sy)
                for (int sx = 0; sx < 8; ++sx)
                {
                    const double px = double(x) - x1 + (2 * sx - 7) / 16.0;
                    const double py = double(y) - y1 + (2 * sy - 7) / 16.0;
                    const double t = length2 ? std::max(0.0, std::min(1.0,
                        (px * dx + py * dy) / length2)) : 0.0;
                    const double ex = px - t * dx, ey = py - t * dy;
                    if (ex * ex + ey * ey <= 0.25) ++coverage;
                }
            if (!coverage) continue;
            const int tx = steep ? y : x, ty = steep ? x : y;
            const auto dst = display_.get_pixel(tx, ty);
            display_.set_pixel(tx, ty, blend(display_.get_pixel_format(), dst, color, coverage));
        }
    }
}
