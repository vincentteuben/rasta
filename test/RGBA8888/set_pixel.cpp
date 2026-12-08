#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGBA8888, set_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233FF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGBA8888/set_pixel.png"));
}
