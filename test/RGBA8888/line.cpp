#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGBA8888, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGBA8888);
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x)
            display.set_pixel(x, y, 0x000000FFu);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 0xFFFFFFFFu);
    gfx.line(0, 32, 63, 32, 0xFFFFFFFFu);
    gfx.line(0, 0, 63, 63, 0xFFFFFFFFu);
    gfx.line(63, 0, 0, 63, 0xFFFFFFFFu);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGBA8888/line.png"));
}
