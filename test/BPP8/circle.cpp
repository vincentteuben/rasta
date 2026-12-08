#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, circle)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.circle(15, 15, 11, 0xFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/circle.png"));
}
