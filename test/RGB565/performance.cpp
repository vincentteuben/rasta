#include "performance.h"

TEST(RGB565, performance)
{
    performance(Display::PixelFormat::RGB565, "RGB565", 0, 0xFFFF);
}
