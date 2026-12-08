#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGBA8888, fill_triangle)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x)
            display.set_pixel(x, y, 0x000000FFu);
    gfx.fill_triangle(4, 4, 26, 4, 4, 26, 0xFFFFFFFFu);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGBA8888/fill_triangle.png"));
}
