#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGBA8888, line_aa)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGBA8888);
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x)
            display.set_pixel(x, y, 0x000000FFu);
    Rasta gfx(display);
    gfx.line_aa(32, 0, 32, 63, 0xFFFFFFFFu);
    gfx.line_aa(0, 32, 63, 32, 0xFFFFFFFFu);
    gfx.line_aa(0, 0, 63, 63, 0xFFFFFFFFu);
    gfx.line_aa(63, 0, 0, 63, 0xFFFFFFFFu);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGBA8888/line_aa.png"));
}

TEST(RGBA8888, get_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::RGBA8888);
    display.set_pixel(1, 1, 0xFFFFFFFFu);
    EXPECT_EQ(uint32_t(0xFFFFFFFFu), display.get_pixel(1, 1));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0u, display.get_pixel(-1, 0));
    EXPECT_EQ(0u, display.get_pixel(3, 1));
}

TEST(RGBA8888, line_aa_alpha)
{
    MemoryDisplay display(5, 5, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    gfx.line_aa(0, 2, 4, 2, 0xFF000080u);
    EXPECT_EQ(0xFF000080u, display.get_pixel(2, 2));
    gfx.line_aa(0, 2, 4, 2, 0x0000FF80u);
    EXPECT_EQ(0x5500AAC0u, display.get_pixel(2, 2));
    gfx.line_aa(-2, 0, 6, 0, 0xFFFFFFFFu);
    EXPECT_FALSE(display.invalid);
    EXPECT_EQ(0xFFFFFFFFu, display.get_pixel(2, 0));
}
