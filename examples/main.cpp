#include <cstdio>
#include "rasta.h"

class ExampleDisplay : public Display
{
public:
    void set_pixel(int x, int y, std::uint32_t color) override
    {
        std::printf("Pixel (%d, %d): %06lX\n", x, y,
                    static_cast<unsigned long>(color));
    }
};

int main()
{
    ExampleDisplay display;
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);
    return 0;
}
