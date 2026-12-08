#include "acceptance_scene.h"

TEST(BPP2, acceptance)
{
    acceptance_scene(Display::PixelFormat::BPP2, "BPP2/acceptance.png",
                     0, 3, 3, 3, 3);
}
