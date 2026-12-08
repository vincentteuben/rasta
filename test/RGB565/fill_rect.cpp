#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB565, fill_rect)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGB565);
    Rasta gfx(display);
    gfx.fill_rect(3, 5, 24, 20, 0xFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB565/fill_rect.png"));
}
