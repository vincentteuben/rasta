#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP1, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::BPP1);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 1);
    gfx.line(0, 32, 63, 32, 1);
    gfx.line(0, 0, 63, 63, 1);
    gfx.line(63, 0, 0, 63, 1);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP1/line.png"));
}
