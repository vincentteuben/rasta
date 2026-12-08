#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(BPP4, acceptance)
{
    crown_acceptance(Display::PixelFormat::BPP4, "BPP4/acceptance.png");
    acceptance_scene(Display::PixelFormat::BPP4, "BPP4/primitive_grid.png",
                     0, 15, 15, 15, 15);
}
