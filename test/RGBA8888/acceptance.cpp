#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(RGBA8888, acceptance)
{
    crown_acceptance(Display::PixelFormat::RGBA8888, "RGBA8888/acceptance.png");
    acceptance_scene(Display::PixelFormat::RGBA8888, "RGBA8888/primitive_grid.png",
                     0x000000FFu, 0xFFFFFFFFu, 0x00FF00FFu, 0xFFFF00FFu, 0xFF0000FFu);
}
