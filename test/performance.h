#pragma once

#include <iomanip>
#include <iostream>
#include <gtest/gtest.h>
#include "performance_core.h"

inline void performance(Display::PixelFormat format, const char* name,
                        uint32_t black, uint32_t white)
{
    std::cout << "\n" << name << " - 64x64 - calls per ~1 second\n";
    EXPECT_TRUE(run_performance(format, black, white,
        [](const char* function, uint64_t count)
        {
            std::cout << std::left << std::setw(24) << function
                      << std::right << std::setw(12) << count << "x" << std::endl;
        }));
}
