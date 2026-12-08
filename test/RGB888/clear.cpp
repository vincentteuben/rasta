#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGB888, clear)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.clear(0xFFFFFF);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGB888/clear.png"));
}
