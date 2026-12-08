#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP2, fill_circle_aa)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP2);
    Rasta gfx(display);
    gfx.fill_circle_aa(15, 15, 11, 3);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP2/fill_circle_aa.png"));
}
