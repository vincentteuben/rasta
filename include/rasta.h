#pragma once

#include "display.h"

class Rasta
{
public:
    explicit Rasta(Display& display);
    void set_pixel(int x, int y, std::uint32_t color);
    void line(int x1, int y1, int x2, int y2, std::uint32_t color);
    void line_aa(int x1, int y1, int x2, int y2, std::uint32_t color);

private:
    Display& display_;
};
