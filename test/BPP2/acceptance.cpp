#include "acceptance_scene.h"
#include "crown_scene.h"

TEST(BPP2, acceptance)
{
    crown_acceptance(Display::PixelFormat::BPP2, "BPP2/acceptance.png");
    acceptance_scene(Display::PixelFormat::BPP2, "BPP2/primitive_grid.png",
                     0, 3, 3, 3, 3);
}
