#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(RGB888, acceptance)
{
    crown_acceptance(Display::PixelFormat::RGB888, "RGB888/acceptance.png");
    acceptance_scene(Display::PixelFormat::RGB888, "RGB888/primitive_grid.png",
                     0, 0xFFFFFF, 0x00FF00, 0xFFFF00, 0xFF0000);
}
