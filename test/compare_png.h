#pragma once

#include <cstddef>
#include <iostream>
#include <vector>
#include <png.h>
#include "display.h"

inline bool compare_png(const Display& display, const char* path)
{
    png_image image = {};
    image.version = PNG_IMAGE_VERSION;
    const int w = display.get_resolution_x();
    const int h = display.get_resolution_y();
    if (!png_image_begin_read_from_file(&image, path) ||
        image.width != unsigned(w) || image.height != unsigned(h))
    {
        png_image_free(&image);
        return false;
    }
    image.format = PNG_FORMAT_RGBA;
    std::vector<uint8_t> reference(PNG_IMAGE_SIZE(image));
    const bool decoded = png_image_finish_read(&image, nullptr, reference.data(), 0, nullptr);
    png_image_free(&image);
    if (!decoded || !display.pixels()) return false;

    const auto* data = static_cast<const uint8_t*>(display.pixels());
    const unsigned bpp = unsigned(display.get_pixel_format());
    for (std::size_t i = 0; i < std::size_t(w) * h; ++i)
    {
        uint8_t r = 0, g = 0, b = 0, a = 255;
        if (bpp <= 8)
        {
            const std::size_t bit = i * bpp;
            const unsigned max = (1u << bpp) - 1;
            const unsigned value = (data[bit / 8] >> (8 - bpp - bit % 8)) & max;
            r = g = b = uint8_t(value * 255 / max);
        }
        else if (bpp == 16)
        {
            const unsigned value = (unsigned(data[i * 2]) << 8) | data[i * 2 + 1];
            const unsigned r5 = value >> 11, g6 = (value >> 5) & 63, b5 = value & 31;
            r = uint8_t((r5 << 3) | (r5 >> 2));
            g = uint8_t((g6 << 2) | (g6 >> 4));
            b = uint8_t((b5 << 3) | (b5 >> 2));
        }
        else if (bpp == 24 || bpp == 32)
        {
            const auto* p = data + i * (bpp / 8);
            r = p[0]; g = p[1]; b = p[2];
            if (bpp == 32) a = p[3];
        }
        else return false;

        const auto* p = reference.data() + i * 4;
        if (p[0] != r || p[1] != g || p[2] != b || p[3] != a)
        {
            std::cerr << "Pixel mismatch at (" << i % w << ", " << i / w << ") in " << path << '\n';
            return false;
        }
    }
    return true;
}
