#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB888, set_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB888/set_pixel.png"));
}
