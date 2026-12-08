#pragma once

#include <stddef.h>
#ifndef __AVR__
#include <vector>
#endif
#include "display.h"

class MemoryDisplay : public Display
{
public:
    MemoryDisplay(int w, int h, PixelFormat pf)
        : Display(w, h, pf)
#ifdef __AVR__
        , buffer_{}
#else
        , buffer_((size_t(w) * h * unsigned(pf) + 7) / 8, 0)
#endif
    {
#ifdef __AVR__
        fits_ = w > 0 && h > 0 && uint32_t(w) * h * unsigned(pf) <= sizeof(buffer_) * 8UL;
        invalid = !fits_;
#endif
    }

    void set_pixel(int x, int y, uint32_t color) override
    {
#ifdef __AVR__
        if (!fits_) return;
#endif
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
        {
            invalid = true;
            return;
        }
        const unsigned bpp = unsigned(get_pixel_format());
        const size_t bit = (size_t(y) * get_resolution_x() + x) * bpp;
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
#ifdef __AVR__
        if (!fits_) return 0;
#endif
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
            return 0;
        const unsigned bpp = unsigned(get_pixel_format());
        const size_t bit = (size_t(y) * get_resolution_x() + x) * bpp;
        if (bpp < 8)
            return (buffer_[bit / 8] >> (8 - bpp - bit % 8)) & ((1u << bpp) - 1);
        uint32_t color = 0;
        for (unsigned i = 0; i < bpp / 8; ++i)
            color = (color << 8) | buffer_[bit / 8 + i];
        return color;
    }

    const void* pixels() const override
    {
#ifdef __AVR__
        return fits_ ? buffer_ : nullptr;
#else
        return buffer_.data();
#endif
    }
    bool invalid = false;

private:
#ifdef __AVR__
    // Uno: at most 12 x 12 RGBA8888, with room for stack and serial buffers.
    uint8_t buffer_[12 * 12 * 4];
    bool fits_;
#else
    std::vector<uint8_t> buffer_;
#endif
};
