#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB565, line_aa)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGB565);
    Rasta gfx(display);
    gfx.line_aa(32, 0, 32, 63, 0xFFFF);
    gfx.line_aa(0, 32, 63, 32, 0xFFFF);
    gfx.line_aa(0, 0, 63, 63, 0xFFFF);
    gfx.line_aa(63, 0, 0, 63, 0xFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB565/line_aa.png"));
}

TEST(RGB565, get_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::RGB565);
    display.set_pixel(1, 1, 0xFFFF);
    EXPECT_EQ(uint32_t(0xFFFF), display.get_pixel(1, 1));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0u, display.get_pixel(-1, 0));
    EXPECT_EQ(0u, display.get_pixel(3, 1));
}
