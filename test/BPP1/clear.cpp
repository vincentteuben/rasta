#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP1, clear)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP1);
    Rasta gfx(display);
    gfx.clear(1);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP1/clear.png"));
}
