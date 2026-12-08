#pragma once

#include <chrono>
#include <iomanip>
#include <iostream>
#include <gtest/gtest.h>
#include "rasta.h"
#include "memory_display.h"

inline void performance(Display::PixelFormat format, const char* name,
                        uint32_t black, uint32_t white)
{
    MemoryDisplay display(64, 64, format);
    Rasta gfx(display);
    using Clock = std::chrono::steady_clock;

    std::cout << "\n" << name << " - 64x64 - calls per ~1 second\n";
    auto measure = [&](const char* function, auto draw, unsigned batch = 1)
    {
        gfx.clear(black); // Setup is not timed.
        uint64_t count = 0;
        const auto start = Clock::now();
        const auto deadline = start + std::chrono::seconds(1);
        do
        {
            for (unsigned i = 0; i < batch; ++i)
            {
                draw((count & 1u) ? black : white);
                ++count;
            }
        }
        while (Clock::now() < deadline);

        std::cout << std::left << std::setw(24) << function
                  << std::right << std::setw(12) << count << "x" << std::endl;
        EXPECT_GT(count, 0u);
        EXPECT_FALSE(display.invalid);
    };

    measure("set_pixel",      [&](uint32_t c) { gfx.set_pixel(32, 32, c); }, 256);
    measure("line",           [&](uint32_t c) { gfx.line(4, 5, 59, 49, c); }, 8);
    measure("line_aa",        [&](uint32_t c) { gfx.line_aa(4, 5, 59, 49, c); });
    measure("clear",          [&](uint32_t c) { gfx.clear(c); });
    measure("rect",           [&](uint32_t c) { gfx.rect(8, 8, 48, 48, c); });
    measure("fill_rect",      [&](uint32_t c) { gfx.fill_rect(8, 8, 48, 48, c); });
    measure("circle",         [&](uint32_t c) { gfx.circle(32, 32, 24, c); });
    measure("circle_aa",      [&](uint32_t c) { gfx.circle_aa(32, 32, 24, c); });
    measure("fill_circle",    [&](uint32_t c) { gfx.fill_circle(32, 32, 24, c); });
    measure("fill_circle_aa", [&](uint32_t c) { gfx.fill_circle_aa(32, 32, 24, c); });
    measure("triangle",       [&](uint32_t c) { gfx.triangle(8, 8, 55, 12, 24, 55, c); });
    measure("fill_triangle",  [&](uint32_t c) { gfx.fill_triangle(8, 8, 55, 12, 24, 55, c); });
}
