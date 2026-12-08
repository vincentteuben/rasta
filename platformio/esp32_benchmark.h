#pragma once

#include "performance_core.h"
#include <Arduino.h>

inline bool benchmark_format(Display::PixelFormat format, const char* name,
                             uint32_t black, uint32_t white)
{
    Serial.printf("\n%s - 64x64 - calls per ~1 second\n", name);
    return run_performance(format, black, white,
        [](const char* function, uint64_t count)
        {
            Serial.printf("%-24s%12llu%s\n", function,
                          static_cast<unsigned long long>(count), "x");
            // Give the idle task time between the one-second measurements.
            // No watchdog changes and no yield in the measured interval.
            delay(10);
        });
}
