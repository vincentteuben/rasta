#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB565, fill_triangle)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGB565);
    Rasta gfx(display);
    gfx.fill_triangle(4, 4, 26, 4, 4, 26, 0xFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB565/fill_triangle.png"));
}
