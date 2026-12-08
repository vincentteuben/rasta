#pragma once

#include <gtest/gtest.h>
#include "rasta.h"
#include "system_font.h"
#include "memory_display.h"
#include "compare_png.h"

// The crown is an application-level composition of existing primitives.
// No image is loaded until the completed framebuffer is compared.
inline uint32_t crown_color(Display::PixelFormat format, uint32_t rgb)
{
    const unsigned r = (rgb >> 16) & 255, g = (rgb >> 8) & 255, b = rgb & 255;
    const unsigned bits = unsigned(format);
    if (bits <= 8)
    {
        const unsigned gray = (54 * r + 183 * g + 19 * b + 128) / 256;
        return (gray * ((1u << bits) - 1) + 127) / 255;
    }
    if (bits == 16) return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
    if (bits == 32) return (rgb << 8) | 255;
    return rgb;
}

inline void draw_crown(Rasta& gfx, Display::PixelFormat format)
{
    const uint32_t background = crown_color(format, 0xE6E6E6);
    const uint32_t black = crown_color(format, 0x000000);
    gfx.clear(background);

    // Hand-traced polygonal silhouette, tessellated into triangles.
    static const int points[][2] = {
        {25, 226},
        {42, 204},
        {59, 181},
        {74, 157},
        {88, 130},
        {100, 104},
        {109, 77},
        {129, 59},
        {147, 83},
        {135, 102},
        {130, 123},
        {130, 141},
        {135, 159},
        {145, 176},
        {160, 188},
        {178, 196},
        {197, 200},
        {218, 199},
        {241, 196},
        {263, 189},
        {283, 179},
        {304, 165},
        {363, 142},
        {350, 205},
        {337, 222},
        {326, 244},
        {318, 268},
        {313, 292},
        {312, 315},
        {318, 338},
        {328, 355},
        {344, 370},
        {362, 379},
        {383, 383},
        {403, 382},
        {421, 377},
        {449, 382},
        {425, 405},
        {402, 413},
        {378, 425},
        {354, 440},
        {331, 457},
        {309, 475},
        {287, 487}
    };
    static const unsigned triangles[][3] = {
        {43, 0, 1},
        {43, 1, 2},
        {43, 2, 3},
        {43, 3, 4},
        {43, 4, 5},
        {5, 6, 7},
        {5, 7, 8},
        {5, 8, 9},
        {5, 9, 10},
        {5, 10, 11},
        {5, 11, 12},
        {43, 5, 12},
        {43, 12, 13},
        {43, 13, 14},
        {43, 14, 15},
        {43, 15, 16},
        {43, 16, 17},
        {43, 17, 18},
        {43, 18, 19},
        {43, 19, 20},
        {43, 20, 21},
        {21, 22, 23},
        {21, 23, 24},
        {21, 24, 25},
        {21, 25, 26},
        {21, 26, 27},
        {43, 21, 27},
        {43, 27, 28},
        {43, 28, 29},
        {43, 29, 30},
        {43, 30, 31},
        {43, 31, 32},
        {43, 32, 33},
        {43, 33, 34},
        {43, 34, 35},
        {35, 36, 37},
        {35, 37, 38},
        {35, 38, 39},
        {35, 39, 40},
        {43, 35, 40},
        {43, 40, 41},
        {41, 42, 43}
    };
    for (const auto& t : triangles)
    {
        const auto& a = points[t[0]];
        const auto& b = points[t[1]];
        const auto& c = points[t[2]];
        gfx.fill_triangle(a[0], a[1], b[0], b[1], c[0], c[1], black);
    }

    // Round finials and inset jewels are real anti-aliased RASTA circles.
    gfx.fill_circle_aa(129, 59, 36, black);
    gfx.fill_circle_aa(129, 59, 22, crown_color(format, 0x901815));
    gfx.fill_circle_aa(363, 142, 61, black);
    gfx.fill_circle_aa(363, 142, 40, crown_color(format, 0x9C642B));
    gfx.fill_circle_aa(449, 382, 36, black);
    gfx.fill_circle_aa(449, 382, 22, crown_color(format, 0x3B8521));
}

inline void crown_acceptance(Display::PixelFormat format, const char* reference)
{
    MemoryDisplay display(512, 512, format);
    Rasta gfx(display);
    gfx.clear(crown_color(format, 0x000000));
    draw_crown(gfx, format);
    // Same 512x512 crown; add the original system font in the free lower-left area.
    gfx.text(20, 426, "RASTA", crown_color(format, 0x000000), font_system, 7);
    EXPECT_FALSE(display.invalid);
    EXPECT_TRUE(compare_png(display, reference));
}
