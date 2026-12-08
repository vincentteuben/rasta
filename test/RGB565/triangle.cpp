#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB565, triangle)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGB565);
    Rasta gfx(display);
    gfx.triangle(4, 4, 26, 4, 4, 26, 0xFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB565/triangle.png"));
}
