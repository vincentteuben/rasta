#include "acceptance_scene.h"

TEST(BPP1, acceptance)
{
    acceptance_scene(Display::PixelFormat::BPP1, "BPP1/acceptance.png",
                     0, 1, 1, 1, 1);
}
