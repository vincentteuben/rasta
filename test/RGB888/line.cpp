#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB888, line)
{
    MemoryDisplay display(64, 64, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.line(32, 0, 32, 63, 0xFFFFFF);
    gfx.line(0, 32, 63, 32, 0xFFFFFF);
    gfx.line(0, 0, 63, 63, 0xFFFFFF);
    gfx.line(63, 0, 0, 63, 0xFFFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB888/line.png"));
}
