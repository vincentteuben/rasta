#include <iostream>
#include <png.h>
#include "rasta.h"

class TestDisplay : public Display
{
public:
    std::uint32_t pixels[3][3] = {};
    bool invalid = false;

    void set_pixel(int x, int y, std::uint32_t color) override
    {
        if (x < 0 || x >= 3 || y < 0 || y >= 3)
        {
            invalid = true;
            return;
        }
        pixels[y][x] = color;
    }
};

int main(int argc, char** argv)
{
    if (argc != 2)
        return 1;

    png_image image = {};
    image.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&image, argv[1]) ||
        image.width != 3 || image.height != 3)
    {
        std::cerr << "Cannot read 3x3 reference.png\n";
        png_image_free(&image);
        return 1;
    }

    image.format = PNG_FORMAT_RGB;
    unsigned char reference[3 * 3 * 3] = {};
    if (!png_image_finish_read(&image, nullptr, reference, 0, nullptr))
    {
        std::cerr << "Cannot decode reference.png\n";
        png_image_free(&image);
        return 1;
    }
    png_image_free(&image);

    TestDisplay display;
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);

    for (int y = 0; y < 3; ++y)
    {
        for (int x = 0; x < 3; ++x)
        {
            const int i = (y * 3 + x) * 3;
            const std::uint32_t expected =
                (std::uint32_t(reference[i]) << 16) |
                (std::uint32_t(reference[i + 1]) << 8) |
                std::uint32_t(reference[i + 2]);
            if (display.invalid || display.pixels[y][x] != expected)
            {
                std::cerr << "FAIL at (" << x << ", " << y << ")\n";
                return 1;
            }
        }
    }

    std::cout << "PASS\n";
    return 0;
}
