#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB888, line_aa)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.line_aa(32, 0, 32, 63, 0xFFFFFF);
    gfx.line_aa(0, 32, 63, 32, 0xFFFFFF);
    gfx.line_aa(0, 0, 63, 63, 0xFFFFFF);
    gfx.line_aa(63, 0, 0, 63, 0xFFFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB888/line_aa.png"));
}

TEST(RGB888, get_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::RGB888);
    display.set_pixel(1, 1, 0xFFFFFF);
    EXPECT_EQ(uint32_t(0xFFFFFF), display.get_pixel(1, 1));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0u, display.get_pixel(-1, 0));
    EXPECT_EQ(0u, display.get_pixel(3, 1));
}

TEST(RGB888, line_aa_blend)
{
    MemoryDisplay display(5, 5, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    display.set_pixel(2, 1, 0x0000FF);
    gfx.line_aa(0, 0, 4, 4, 0xFF0000);
    const auto pixel = display.get_pixel(2, 1);
    EXPECT_GT((pixel >> 16) & 255, 0u);
    EXPECT_LT((pixel >> 16) & 255, 255u);
    EXPECT_EQ(255u, ((pixel >> 16) & 255) + (pixel & 255));
    EXPECT_EQ(0u, (pixel >> 8) & 255);
    EXPECT_FALSE(display.invalid);
}
