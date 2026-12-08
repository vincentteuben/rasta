#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(BPP8, acceptance)
{
    crown_acceptance(Display::PixelFormat::BPP8, "BPP8/acceptance.png");
    acceptance_scene(Display::PixelFormat::BPP8, "BPP8/primitive_grid.png",
                     0, 255, 255, 255, 255);
}
