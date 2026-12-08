#pragma once

#include "performance_core.h"

inline bool benchmark_format(Display::PixelFormat format, const char* name,
                             uint32_t black, uint32_t white)
{
    Serial.println();
    Serial.print(name);
    Serial.println(F(" - 12x12 - calls per ~1 second"));
    return run_performance<12>(format, black, white,
        [](const char* function, uint32_t count)
        {
            Serial.print(function);
            Serial.print('\t');
            Serial.print(count);
            Serial.println('x');
        });
}
