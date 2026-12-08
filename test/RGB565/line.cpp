#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB565, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGB565);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 0xFFFF);
    gfx.line(0, 32, 63, 32, 0xFFFF);
    gfx.line(0, 0, 63, 63, 0xFFFF);
    gfx.line(63, 0, 0, 63, 0xFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB565/line.png"));
}
