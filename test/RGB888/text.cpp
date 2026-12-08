#include "text_scene.h"

TEST(RGB888, text)
{
    text_scene(Display::PixelFormat::RGB888, "RGB888/text.png", 0, 0xFFFFFF);
}
