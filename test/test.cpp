#include <gtest/gtest.h>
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

TEST(RGB888, set_pixel)
{
    png_image image = {};
    image.version = PNG_IMAGE_VERSION;
    const bool opened = png_image_begin_read_from_file(
        &image, "RGB888/set_pixel.png");
    if (!opened || image.width != 3 || image.height != 3)
    {
        png_image_free(&image);
        FAIL() << "Cannot read 3x3 RGB888/set_pixel.png";
    }

    image.format = PNG_FORMAT_RGB;
    unsigned char reference[3 * 3 * 3] = {};
    const bool decoded = png_image_finish_read(
        &image, nullptr, reference, 0, nullptr);
    png_image_free(&image);
    ASSERT_TRUE(decoded);

    TestDisplay display;
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);

    EXPECT_FALSE(display.invalid);
    for (int y = 0; y < 3; ++y)
    {
        for (int x = 0; x < 3; ++x)
        {
            const int i = (y * 3 + x) * 3;
            const std::uint32_t expected =
                (std::uint32_t(reference[i]) << 16) |
                (std::uint32_t(reference[i + 1]) << 8) |
                std::uint32_t(reference[i + 2]);
            EXPECT_EQ(expected, display.pixels[y][x])
                << "Pixel (" << x << ", " << y << ")";
        }
    }
}
