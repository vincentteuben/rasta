#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP4, set_pixel)
{
    MemoryDisplay display(3, 3, Display::PixelFormat::BPP4);
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 8);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP4/set_pixel.png"));
}
