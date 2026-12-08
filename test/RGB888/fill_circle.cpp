#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB888, fill_circle)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.fill_circle(15, 15, 11, 0xFFFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB888/fill_circle.png"));
}
