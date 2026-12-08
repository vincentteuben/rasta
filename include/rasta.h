#pragma once

#include "display.h"

class Rasta
{
public:
    explicit Rasta(Display& display);
    void set_pixel(int x, int y, std::uint32_t color);
    void line(int x1, int y1, int x2, int y2, std::uint32_t color);
    void line_aa(int x1, int y1, int x2, int y2, std::uint32_t color);

    void clear(uint32_t color);
    void rect(int x, int y, int w, int h, uint32_t color);
    void fill_rect(int x, int y, int w, int h, uint32_t color);
    void circle(int x, int y, int r, uint32_t color);
    void circle_aa(int x, int y, int r, uint32_t color);
    void fill_circle(int x, int y, int r, uint32_t color);
    void fill_circle_aa(int x, int y, int r, uint32_t color);
    void triangle(int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color);
    void fill_triangle(int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color);

private:
    Display& display_;
};
