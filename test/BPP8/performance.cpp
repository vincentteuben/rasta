#include "performance.h"

TEST(BPP8, performance)
{
    performance(Display::PixelFormat::BPP8, "BPP8", 0, 0xFF);
}
