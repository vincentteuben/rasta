#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"
#include "compare_png.h"

TEST(RGBA8888, clear)
{
    MemoryDisplay display(32, 32, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    gfx.clear(0xFFFFFFFFu);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, "RGBA8888/clear.png"));
}
