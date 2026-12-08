#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, set_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x80);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/set_pixel.png"));
}
