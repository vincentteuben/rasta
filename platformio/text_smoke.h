#pragma once

#include <unity.h>
#include "rasta.h"
#include "system_font.h"
#include "memory_display.h"

inline void test_text_smoke()
{
    MemoryDisplay display(12, 12, Display::PixelFormat::RGBA8888);
    Rasta gfx(display);
    gfx.clear(0x000000FFu);
    gfx.text(1, 1, "A", 0xFFFFFFFFu, font_system);
    TEST_ASSERT_EQUAL_INT(26, gfx.text_width("RASTA", font_system));
    TEST_ASSERT_EQUAL_INT(8, gfx.text_height(font_system));
    TEST_ASSERT_EQUAL_HEX32(0x000000FFu, display.get_pixel(1, 1));
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFFu, display.get_pixel(2, 1));
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFFu, display.get_pixel(3, 1));
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFFu, display.get_pixel(1, 4));
    TEST_ASSERT_FALSE(display.invalid);
}
