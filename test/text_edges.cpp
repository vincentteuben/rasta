#include <gtest/gtest.h>
#include <limits.h>
#include "rasta.h"
#include "system_font.h"
#include "memory_display.h"

TEST(Text, measurements_and_invalid_input)
{
    MemoryDisplay display(8, 8, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    EXPECT_EQ(3, gfx.text_width(" ", font_system));
    EXPECT_EQ(26, gfx.text_width("RASTA", font_system));
    EXPECT_EQ(182, gfx.text_width("A\nRASTA", font_system, 7));
    EXPECT_EQ(8, gfx.text_height(font_system));
    EXPECT_EQ(56, gfx.text_height(font_system, 7));
    EXPECT_EQ(gfx.text_width("?", font_system), gfx.text_width("\x01", font_system));
    EXPECT_EQ(0, gfx.text_width("", font_system));
    EXPECT_EQ(0, gfx.text_width(nullptr, font_system));
    EXPECT_EQ(0, gfx.text_width("A", font_system, 0));
    EXPECT_EQ(0, gfx.text_height(font_system, -1));
    EXPECT_EQ(INT_MAX, gfx.text_width("RASTA", font_system, INT_MAX));
    Font invalid = font_system;
    invalid.data_size = 1;
    EXPECT_EQ(0, gfx.text_width("A", invalid));
    EXPECT_EQ(0, gfx.text_height(invalid));
    gfx.clear(0x123456);
    gfx.text(0, 0, nullptr, 0xFFFFFF, font_system);
    gfx.text(0, 0, "A", 0xFFFFFF, invalid);
    gfx.text(0, 0, "A", 0xFFFFFF, font_system, -1);
    gfx.text(INT_MAX, INT_MAX, "RASTA", 0xFFFFFF, font_system, INT_MAX);
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            EXPECT_EQ(0x123456u, display.get_pixel(x, y));
    EXPECT_FALSE(display.invalid);
}

TEST(Text, grid_atlas_and_proportional_advances)
{
    // Four 2x2 glyph cells in a two-column atlas, row-major, no row padding.
    const uint8_t pixels[] = {0x96, 0x69};
    const uint8_t widths[] = {1, 2, 1, 2};
    const Font font = {4, 4, 2, 2, 'A', 4, 1, pixels, 2, widths, false};
    MemoryDisplay display(5, 5, Display::PixelFormat::BPP1);
    Rasta gfx(display);
    gfx.text(1, 1, "C", 1, font, 2);
    EXPECT_EQ(2, gfx.text_width("C", font, 2));
    EXPECT_EQ(6, gfx.text_width("CD", font, 2));
    EXPECT_EQ(4, gfx.text_height(font, 2));
    for (int y = 0; y < 5; ++y)
        for (int x = 0; x < 5; ++x)
            EXPECT_EQ(unsigned((x >= 3 && y >= 1 && y <= 2) ||
                               (x >= 1 && x <= 2 && y >= 3)), display.get_pixel(x, y));
    EXPECT_FALSE(display.invalid);
}

TEST(Text, mask_depths_and_exact_alpha)
{
    using F = Display::PixelFormat;
    const F formats[] = {F::BPP1, F::BPP2, F::BPP4, F::BPP8,
                         F::RGB565, F::RGB888, F::RGBA8888};
    const uint32_t white[] = {1, 3, 15, 255, 0xFFFF, 0xFFFFFF, 0xFFFFFFFFu};
    const uint8_t mask1[] = {0x70}, mask2[] = {0x1B},
                  mask4[] = {0x05, 0xAF}, mask8[] = {0, 85, 170, 255};
    const uint8_t* masks[] = {mask1, mask2, mask4, mask8};
    const unsigned depths[] = {1, 2, 4, 8};
    const uint32_t expected[][4] = {
        {0,0,1,1}, {0,1,2,3}, {0,5,10,15}, {0,85,170,255},
        {0,0x52AA,0xAD55,0xFFFF}, {0,0x555555,0xAAAAAA,0xFFFFFF},
        {0xFF,0x555555FF,0xAAAAAAFF,0xFFFFFFFFu}
    };
    for (unsigned f = 0; f < 7; ++f)
        for (unsigned m = 0; m < 4; ++m)
        {
            MemoryDisplay display(4, 1, formats[f]);
            Rasta gfx(display);
            const uint32_t black = f == 6 ? 255 : 0;
            gfx.clear(black);
            const Font font = {4, 1, 1, 4, 'A', 1, uint8_t(depths[m]),
                               masks[m], (4 * depths[m] + 7) / 8, nullptr, false};
            gfx.text(0, 0, "A", white[f], font);
            for (int x = 0; x < 4; ++x)
                EXPECT_EQ(m == 0 ? (x == 0 ? black : white[f]) : expected[f][x],
                          display.get_pixel(x, 0));
            EXPECT_FALSE(display.invalid);
        }
    MemoryDisplay display(4, 1, F::RGBA8888);
    Rasta gfx(display);
    const uint8_t exact[] = {0, 1, 127, 254};
    const Font font = {4, 1, 1, 4, 'A', 1, 8, exact, 4, nullptr, false};
    gfx.clear(0x000000FFu);
    gfx.text(0, 0, "A", 0xFFFFFFFFu, font);
    EXPECT_EQ(0x010101FFu, display.get_pixel(1, 0));
    EXPECT_EQ(0x7F7F7FFFu, display.get_pixel(2, 0));
    EXPECT_EQ(0xFEFEFEFFu, display.get_pixel(3, 0));
    gfx.clear(0);
    gfx.text(0, 0, "A", 0xFF000080u, font);
    EXPECT_EQ(0xFF000040u, display.get_pixel(2, 0));
    EXPECT_EQ(0u, display.get_pixel(0, 0));
}
