#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP4, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::BPP4);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 0xF);
    gfx.line(0, 32, 63, 32, 0xF);
    gfx.line(0, 0, 63, 63, 0xF);
    gfx.line(63, 0, 0, 63, 0xF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP4/line.png"));
}
