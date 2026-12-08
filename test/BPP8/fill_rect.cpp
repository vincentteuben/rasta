#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP8, fill_rect)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP8);
    Rasta gfx(display);
    gfx.fill_rect(3, 5, 24, 20, 0xFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP8/fill_rect.png"));
}
