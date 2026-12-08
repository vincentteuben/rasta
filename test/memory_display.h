#pragma once

#include <vector>
#include <cstddef>
#include "display.h"

class MemoryDisplay : public Display
{
public:
    MemoryDisplay(int w, int h, PixelFormat pf)
        : Display(w, h, pf), buffer_((std::size_t(w) * h * unsigned(pf) + 7) / 8, 0)
    {
    }

    void set_pixel(int x, int y, uint32_t color) override
    {
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
        {
            invalid = true;
            return;
        }
        const unsigned bpp = unsigned(get_pixel_format());
        const std::size_t bit = (std::size_t(y) * get_resolution_x() + x) * bpp;
        if (bpp < 8)
        {
            const unsigned shift = 8 - bpp - unsigned(bit % 8);
            const unsigned mask = (1u << bpp) - 1;
            auto& byte = buffer_[bit / 8];
            byte = uint8_t((byte & ~(mask << shift)) | ((color & mask) << shift));
        }
        else
        {
            for (unsigned i = 0; i < bpp / 8; ++i)
                buffer_[bit / 8 + i] = uint8_t(color >> (bpp - 8 - i * 8));
        }
    }

    uint32_t get_pixel(int x, int y) const override
    {
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
            return 0;
        const unsigned bpp = unsigned(get_pixel_format());
        const std::size_t bit = (std::size_t(y) * get_resolution_x() + x) * bpp;
        if (bpp < 8)
            return (buffer_[bit / 8] >> (8 - bpp - bit % 8)) & ((1u << bpp) - 1);
        uint32_t color = 0;
        for (unsigned i = 0; i < bpp / 8; ++i)
            color = (color << 8) | buffer_[bit / 8 + i];
        return color;
    }

    const void* pixels() const override { return buffer_.data(); }
    bool invalid = false;

private:
    std::vector<uint8_t> buffer_;
};
