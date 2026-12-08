#include "performance.h"

TEST(RGBA8888, performance)
{
    performance(Display::PixelFormat::RGBA8888, "RGBA8888", 0x000000FFu, 0xFFFFFFFFu);
}
