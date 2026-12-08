#include "text_scene.h"

TEST(BPP4, text)
{
    text_scene(Display::PixelFormat::BPP4, "BPP4/text.png", 0, 0xF);
}
