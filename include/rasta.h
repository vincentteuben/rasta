#pragma once

#include "display.h"

class Rasta
{
public:
    explicit Rasta(Display& display);
    void set_pixel(int x, int y, std::uint32_t color);

private:
    Display& display_;
};
