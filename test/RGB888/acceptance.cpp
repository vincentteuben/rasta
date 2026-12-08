#include "acceptance_scene.h"

TEST(RGB888, acceptance)
{
    acceptance_scene(Display::PixelFormat::RGB888, "RGB888/acceptance.png",
                     0, 0xFFFFFF, 0x00FF00, 0xFFFF00, 0xFF0000);
}
