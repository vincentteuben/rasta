#pragma once

#include <cstdint>

class Display
{
public:
    virtual ~Display() = default;
    virtual void set_pixel(int x, int y, std::uint32_t color) = 0;
};
