#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP1, fill_rect)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP1);
    Rasta gfx(display);
    gfx.fill_rect(3, 5, 24, 20, 1);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP1/fill_rect.png"));
}
