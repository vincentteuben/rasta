#include "rasta.h"
#include <cstdlib>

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
