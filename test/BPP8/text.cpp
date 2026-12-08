#include "text_scene.h"

TEST(BPP8, text)
{
    text_scene(Display::PixelFormat::BPP8, "BPP8/text.png", 0, 0xFF);
}
