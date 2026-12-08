#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"

TEST(Primitives, clear_overwrites_and_empty_rectangles)
{
    MemoryDisplay display(5, 4, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.clear(0x123456);
    gfx.rect(0, 0, 0, 4, 0xFFFFFF);
    gfx.fill_rect(0, 0, 4, -1, 0xFFFFFF);
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 5; ++x)
            EXPECT_EQ(0x123456u, display.get_pixel(x, y));
    gfx.clear(0);
    EXPECT_EQ(0u, display.get_pixel(4, 3));
    EXPECT_FALSE(display.invalid);
}

TEST(Primitives, clipped_rect_and_circle)
{
    MemoryDisplay display(5, 5, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.rect(-2, -2, 5, 5, 0xFFFFFF);
    EXPECT_EQ(0u, display.get_pixel(0, 0));
    EXPECT_EQ(0xFFFFFFu, display.get_pixel(2, 0));
    EXPECT_EQ(0xFFFFFFu, display.get_pixel(0, 2));
    gfx.fill_rect(-2, -2, 3, 3, 0x112233);
    EXPECT_EQ(0x112233u, display.get_pixel(0, 0));
    gfx.circle(0, 0, 2, 0xFFFFFF);
    gfx.fill_circle_aa(4, 4, 2, 0xFFFFFF);
    EXPECT_FALSE(display.invalid);
}

TEST(Primitives, radius_zero_and_negative)
{
    MemoryDisplay display(5, 5, Display::PixelFormat::RGB888);
    Rasta gfx(display);
    gfx.circle(2, 2, -1, 0xFFFFFF);
    EXPECT_EQ(0u, display.get_pixel(2, 2));
    gfx.circle(2, 2, 0, 0xFFFFFF);
    EXPECT_EQ(0xFFFFFFu, display.get_pixel(2, 2));
    gfx.fill_circle_aa(1, 1, 0, 0x112233);
    EXPECT_EQ(0x112233u, display.get_pixel(1, 1));
    EXPECT_FALSE(display.invalid);
}

TEST(Primitives, triangle_winding)
{
    MemoryDisplay a(9, 9, Display::PixelFormat::RGB888);
    MemoryDisplay b(9, 9, Display::PixelFormat::RGB888);
    Rasta ga(a), gb(b);
    ga.fill_triangle(1, 2, 7, 3, 3, 8, 0x112233);
    gb.fill_triangle(3, 8, 7, 3, 1, 2, 0x112233);
    for (int y = 0; y < 9; ++y)
        for (int x = 0; x < 9; ++x)
            EXPECT_EQ(a.get_pixel(x, y), b.get_pixel(x, y));
    EXPECT_EQ(0x112233u, a.get_pixel(3, 4));
    EXPECT_FALSE(a.invalid);
    EXPECT_FALSE(b.invalid);
}

TEST(Primitives, antialias_blends_existing_color)
{
    MemoryDisplay display(9, 9, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    gfx.clear(0x0000FFFFu);
    gfx.fill_circle_aa(4, 4, 3, 0xFF000080u);
    EXPECT_EQ(0x80007FFFu, display.get_pixel(4, 4));
    EXPECT_EQ(0x0000FFFFu, display.get_pixel(0, 0));
    EXPECT_FALSE(display.invalid);
}

TEST(Primitives, hardware_acceleration_interface)
{
    class AcceleratedDisplay : public MemoryDisplay
    {
    public:
        AcceleratedDisplay() : MemoryDisplay(5, 4, PixelFormat::RGBA8888) {}
        int clears = 0, rectangles = 0, spans = 0;

        void clear(uint32_t color) override
        {
            ++clears;
            Display::clear(color);
        }
        void fill_rect(int x, int y, int w, int h, uint32_t color) override
        {
            ++rectangles;
            EXPECT_TRUE(x >= 0 && y >= 0 && w > 0 && h > 0);
            EXPECT_TRUE(x + w <= get_resolution_x() && y + h <= get_resolution_y());
            Display::fill_rect(x, y, w, h, color);
        }
        void fill_span(int x, int y, int w, uint32_t color) override
        {
            ++spans;
            EXPECT_TRUE(x >= 0 && y >= 0 && w > 0);
            EXPECT_TRUE(x + w <= get_resolution_x() && y < get_resolution_y());
            Display::fill_span(x, y, w, color);
        }
    } display;
    Rasta gfx(display);
    gfx.clear(0x12345678);
    EXPECT_EQ(1, display.clears);
    EXPECT_EQ(1, display.rectangles);
    EXPECT_EQ(4, display.spans);
    gfx.fill_rect(-2, 1, 5, 8, 0xABCDEF12);
    EXPECT_EQ(2, display.rectangles);
    EXPECT_EQ(7, display.spans);
    gfx.fill_rect(8, 8, 2, 2, 0);
    gfx.fill_rect(0, 0, 0, 2, 0);
    EXPECT_EQ(2, display.rectangles);
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 5; ++x)
            EXPECT_EQ(y >= 1 && x < 3 ? 0xABCDEF12u : 0x12345678u,
                      display.get_pixel(x, y));
    gfx.rect(-1, 0, 4, 3, 0xFFFFFFFF);
    EXPECT_EQ(9, display.spans);
    EXPECT_EQ(0xFFFFFFFFu, display.get_pixel(0, 0));
    EXPECT_EQ(0xFFFFFFFFu, display.get_pixel(2, 1));
    EXPECT_EQ(0xABCDEF12u, display.get_pixel(1, 1));
    EXPECT_FALSE(display.invalid);
}
