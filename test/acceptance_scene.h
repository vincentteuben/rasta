#pragma once

#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

inline void acceptance_scene(Display::PixelFormat format, const char* reference,
                             uint32_t black, uint32_t white,
                             uint32_t green, uint32_t yellow, uint32_t red)
{
    MemoryDisplay display(192, 144, format);
    Rasta gfx(display);

    // Dirty the entire framebuffer first, so clear is tested as an overwrite.
    for (int y = 0; y < 144; ++y)
        for (int x = 0; x < 192; ++x)
            display.set_pixel(x, y, white);
    gfx.clear(black);

    // 4 columns x 3 rows, each tile 48 x 48.
    // Row 1: clear, set_pixel, line, line_aa.
    for (int y = 8; y <= 40; y += 8)
        for (int x = 8; x <= 40; x += 8)
            gfx.set_pixel(48 + x, y, green);
    gfx.line(104, 8, 135, 39, green);
    gfx.line_aa(152, 8, 183, 39, green);

    // Row 2: rect, fill_rect, circle, circle_aa.
    gfx.rect(8, 58, 32, 28, yellow);
    gfx.fill_rect(56, 58, 32, 28, yellow);
    gfx.circle(120, 72, 16, yellow);
    gfx.circle_aa(168, 72, 16, yellow);

    // Row 3: fill_circle, fill_circle_aa, triangle, fill_triangle.
    gfx.fill_circle(24, 120, 16, red);
    gfx.fill_circle_aa(72, 120, 16, red);
    gfx.triangle(104, 104, 135, 104, 104, 135, red);
    gfx.fill_triangle(152, 104, 183, 104, 152, 135, red);

    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, reference));
}
