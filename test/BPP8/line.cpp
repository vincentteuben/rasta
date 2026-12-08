#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 0xFF);
    gfx.line(0, 32, 63, 32, 0xFF);
    gfx.line(0, 0, 63, 63, 0xFF);
    gfx.line(63, 0, 0, 63, 0xFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/line.png"));
}
