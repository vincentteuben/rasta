#include "acceptance_scene.h"

TEST(BPP4, acceptance)
{
    acceptance_scene(Display::PixelFormat::BPP4, "BPP4/acceptance.png",
                     0, 0xF, 0xF, 0xF, 0xF);
}
