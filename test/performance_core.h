#pragma once

#include "rasta.h"
#include "memory_display.h"

#ifdef __AVR__
#include <Arduino.h>
#else
#include <chrono>
#endif

template <class Draw, class Report>
bool measure_performance(MemoryDisplay& display, Rasta& gfx, uint32_t black,
                         uint32_t white, Report& report, const char* function,
                         Draw draw, unsigned batch = 1)
{
    gfx.clear(black); // Setup is not timed.
#ifdef __AVR__
    uint32_t count = 0;
    const uint32_t start = micros();
#else
    uint64_t count = 0;
    using Clock = std::chrono::steady_clock;
    const auto deadline = Clock::now() + std::chrono::seconds(1);
#endif
    do
    {
        for (unsigned i = 0; i < batch; ++i)
        {
            draw((count & 1u) ? black : white);
            ++count;
        }
    }
#ifdef __AVR__
    while (uint32_t(micros() - start) < 1000000UL);
#else
    while (Clock::now() < deadline);
#endif
    report(function, count);
    return count > 0 && !display.invalid;
}

template <int Size = 64, class Report>
bool run_performance(Display::PixelFormat format, uint32_t black, uint32_t white,
                     Report report)
{
    MemoryDisplay display(Size, Size, format);
    if (display.invalid) return false;
    Rasta gfx(display);
    bool passed = true;
    // Preserve 64x64 geometry; scale coordinates for small-RAM targets.
    const auto s = [](int x) { return x * Size / 64; };
    passed = measure_performance(display, gfx, black, white, report, "set_pixel",
        [&](uint32_t c) { gfx.set_pixel(s(32), s(32), c); }, 256) && passed;
    passed = measure_performance(display, gfx, black, white, report, "line",
        [&](uint32_t c) { gfx.line(s(4), s(5), s(59), s(49), c); }, 8) && passed;
    passed = measure_performance(display, gfx, black, white, report, "line_aa",
        [&](uint32_t c) { gfx.line_aa(s(4), s(5), s(59), s(49), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "clear",
        [&](uint32_t c) { gfx.clear(c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "rect",
        [&](uint32_t c) { gfx.rect(s(8), s(8), s(48), s(48), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "fill_rect",
        [&](uint32_t c) { gfx.fill_rect(s(8), s(8), s(48), s(48), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "circle",
        [&](uint32_t c) { gfx.circle(s(32), s(32), s(24), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "circle_aa",
        [&](uint32_t c) { gfx.circle_aa(s(32), s(32), s(24), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "fill_circle",
        [&](uint32_t c) { gfx.fill_circle(s(32), s(32), s(24), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "fill_circle_aa",
        [&](uint32_t c) { gfx.fill_circle_aa(s(32), s(32), s(24), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "triangle",
        [&](uint32_t c) { gfx.triangle(s(8), s(8), s(55), s(12), s(24), s(55), c); }) && passed;
    passed = measure_performance(display, gfx, black, white, report, "fill_triangle",
        [&](uint32_t c) { gfx.fill_triangle(s(8), s(8), s(55), s(12), s(24), s(55), c); }) && passed;
    return passed;
}
