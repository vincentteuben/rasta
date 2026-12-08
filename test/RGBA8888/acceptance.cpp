#include "acceptance_scene.h"

TEST(RGBA8888, acceptance)
{
    acceptance_scene(Display::PixelFormat::RGBA8888, "RGBA8888/acceptance.png",
                     0x000000FFu, 0xFFFFFFFFu, 0x00FF00FFu, 0xFFFF00FFu, 0xFF0000FFu);
}
