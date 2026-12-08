#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, line_aa)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.line_aa(32, 0, 32, 63, 0xFF);
    gfx.line_aa(0, 32, 63, 32, 0xFF);
    gfx.line_aa(0, 0, 63, 63, 0xFF);
    gfx.line_aa(63, 0, 0, 63, 0xFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/line_aa.png"));
}

TEST(BPP8, get_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::BPP8);
    display.set_pixel(1, 1, 0xFF);
    EXPECT_EQ(uint32_t(0xFF), display.get_pixel(1, 1));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0u, display.get_pixel(-1, 0));
    EXPECT_EQ(0u, display.get_pixel(3, 1));
}
