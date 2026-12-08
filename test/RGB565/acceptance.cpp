#include "acceptance_scene.h"

TEST(RGB565, acceptance)
{
    acceptance_scene(Display::PixelFormat::RGB565, "RGB565/acceptance.png",
                     0, 0xFFFF, 0x07E0, 0xFFE0, 0xF800);
}
