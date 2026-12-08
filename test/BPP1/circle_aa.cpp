#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP1, circle_aa)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP1);
    Rasta gfx(display);
    gfx.circle_aa(15, 15, 11, 1);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP1/circle_aa.png"));
}
