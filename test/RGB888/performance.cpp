#include "performance.h"

TEST(RGB888, performance)
{
    performance(Display::PixelFormat::RGB888, "RGB888", 0, 0xFFFFFF);
}
