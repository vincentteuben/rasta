#include "acceptance_scene.h"

TEST(BPP8, acceptance)
{
    acceptance_scene(Display::PixelFormat::BPP8, "BPP8/acceptance.png",
                     0, 0xFF, 0xFF, 0xFF, 0xFF);
}
