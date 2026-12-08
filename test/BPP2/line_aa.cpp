#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP2, line_aa)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::BPP2);
    Rasta gfx(display);
    gfx.line_aa(32, 0, 32, 63, 3);
    gfx.line_aa(0, 32, 63, 32, 3);
    gfx.line_aa(0, 0, 63, 63, 3);
    gfx.line_aa(63, 0, 0, 63, 3);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP2/line_aa.png"));
}

TEST(BPP2, get_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::BPP2);
    display.set_pixel(1, 1, 3);
    EXPECT_EQ(uint32_t(3), display.get_pixel(1, 1));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0u, display.get_pixel(-1, 0));
    EXPECT_EQ(0u, display.get_pixel(3, 1));
}
