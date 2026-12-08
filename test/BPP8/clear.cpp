#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, clear)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.clear(0xFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/clear.png"));
}
