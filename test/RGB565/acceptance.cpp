#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(RGB565, acceptance)
{
    crown_acceptance(Display::PixelFormat::RGB565, "RGB565/acceptance.png");
    acceptance_scene(Display::PixelFormat::RGB565, "RGB565/primitive_grid.png",
                     0, 0xFFFF, 0x07E0, 0xFFE0, 0xF800);
}
