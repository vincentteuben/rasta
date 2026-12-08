#include "text_scene.h"

TEST(RGBA8888, text)
{
    text_scene(Display::PixelFormat::RGBA8888, "RGBA8888/text.png", 0x000000FFu, 0xFFFFFFFFu);
}
