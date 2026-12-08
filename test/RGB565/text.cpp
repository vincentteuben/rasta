#include "text_scene.h"

TEST(RGB565, text)
{
    text_scene(Display::PixelFormat::RGB565, "RGB565/text.png", 0, 0xFFFF);
}
