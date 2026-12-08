#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(BPP2, rect)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::BPP2);
    Rasta gfx(display);
    gfx.rect(3, 5, 24, 20, 3);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "BPP2/rect.png"));
}
