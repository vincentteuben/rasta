#include <cstdio>
#include "rasta.h"
#include "system_font.h"

class ExampleDisplay : public Display
{
public:
    ExampleDisplay() : Display(3, 3, PixelFormat::RGB888) {}

    void set_pixel(int x, int y, uint32_t color) override
    {
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
            return;
        auto* p = buffer_ + (y * get_resolution_x() + x) * 3;
        p[0] = uint8_t(color >> 16);
        p[1] = uint8_t(color >> 8);
        p[2] = uint8_t(color);
    }

    uint32_t get_pixel(int x, int y) const override
    {
        if (x < 0 || y < 0 || x >= get_resolution_x() || y >= get_resolution_y())
            gfx.text(0, 0, "RASTA", 0xFFFFFF, font_system);
    std::printf("Text: %d x %d pixels\n", gfx.text_width("RASTA", font_system),
                gfx.text_height(font_system));
    return 0;
        const auto* p = buffer_ + (y * get_resolution_x() + x) * 3;
        return (uint32_t(p[0]) << 16) | (uint32_t(p[1]) << 8) | p[2];
    }

    const void* pixels() const override { return buffer_; }

private:
    uint8_t buffer_[27] = {};
};

int main()
{
    ExampleDisplay display;
    // Optional bulk operations work even without hardware overrides.
    display.clear(0);
    display.fill_rect(0, 0, 2, 2, 0x112233);
    display.fill_span(0, 2, 3, 0xFFFFFF);

    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);
    const auto* p = static_cast<const uint8_t*>(display.pixels());
    std::printf("Pixel (1, 1): %02X%02X%02X\n",
                unsigned(p[12]), unsigned(p[13]), unsigned(p[14]));
    gfx.line(0, 0, 2, 2, 0xFFFFFF);
    gfx.line_aa(0, 0, 2, 1, 0xFFFFFF);
    gfx.clear(0);
    gfx.rect(0, 0, 3, 3, 0xFFFFFF);
    gfx.fill_rect(0, 0, 2, 2, 0x112233);
    gfx.circle(1, 1, 1, 0xFFFFFF);
    gfx.circle_aa(1, 1, 1, 0xFFFFFF);
    gfx.fill_circle(1, 1, 1, 0xFFFFFF);
    gfx.fill_circle_aa(1, 1, 1, 0xFFFFFF);
    gfx.triangle(0, 0, 2, 0, 1, 2, 0xFFFFFF);
    gfx.fill_triangle(0, 0, 2, 0, 1, 2, 0xFFFFFF);
    return 0;
}
