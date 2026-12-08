#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(BPP1, acceptance)
{
    crown_acceptance(Display::PixelFormat::BPP1, "BPP1/acceptance.png");
    acceptance_scene(Display::PixelFormat::BPP1, "BPP1/primitive_grid.png",
                     0, 1, 1, 1, 1);
}
