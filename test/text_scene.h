#pragma once

#include <gtest/gtest.h>
#include "rasta.h"
#include "system_font.h"
#include "memory_display.h"
#include "compare_png.h"

inline void text_scene(Display::PixelFormat format, const char* reference,
                       uint32_t black, uint32_t white)
{
    MemoryDisplay display(128, 112, format);
    Rasta gfx(display);
    gfx.clear(black);
    // Exercise every printable ASCII glyph, including the space.
    for (int i = 0; i < 95; i += 16)
    {
        char row[17] = {};
        for (int j = 0; j < 16 && i + j < 95; ++j)
            row[j] = char(32 + i + j);
        gfx.text(2, 2 + i / 16 * 8, row, white, font_system);
    }
    gfx.text(4, 52, "RASTA", white, font_system, 3);
    gfx.text(85, 52, "Hello!", white, font_system, 2);
    gfx.text(88, 76, "A\nB", white, font_system, 2);
    gfx.text(-3, 92, "XYZ", white, font_system, 2);
    gfx.text(100, 103, "\x01", white, font_system, 2);
    EXPECT_EQ(26, gfx.text_width("RASTA", font_system));
    EXPECT_EQ(78, gfx.text_width("RASTA\nA", font_system, 3));
    EXPECT_EQ(24, gfx.text_height(font_system, 3));
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, reference));
}
