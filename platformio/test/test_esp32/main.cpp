#include "../../esp32_benchmark.h"
#include <unity.h>
#include "../../text_smoke.h"

using F = Display::PixelFormat;
void test_BPP1() { TEST_ASSERT_TRUE(benchmark_format(F::BPP1, "BPP1", 0, 1)); }
void test_BPP2() { TEST_ASSERT_TRUE(benchmark_format(F::BPP2, "BPP2", 0, 3)); }
void test_BPP4() { TEST_ASSERT_TRUE(benchmark_format(F::BPP4, "BPP4", 0, 0xF)); }
void test_BPP8() { TEST_ASSERT_TRUE(benchmark_format(F::BPP8, "BPP8", 0, 0xFF)); }
void test_RGB565() { TEST_ASSERT_TRUE(benchmark_format(F::RGB565, "RGB565", 0, 0xFFFF)); }
void test_RGB888() { TEST_ASSERT_TRUE(benchmark_format(F::RGB888, "RGB888", 0, 0xFFFFFF)); }
void test_RGBA8888() { TEST_ASSERT_TRUE(benchmark_format(F::RGBA8888, "RGBA8888", 0x000000FFu, 0xFFFFFFFFu)); }

void setup()
{
    Serial.begin(115200);
    delay(3000);
    UNITY_BEGIN();
    RUN_TEST(test_BPP1);
    RUN_TEST(test_BPP2);
    RUN_TEST(test_BPP4);
    RUN_TEST(test_BPP8);
    RUN_TEST(test_RGB565);
    RUN_TEST(test_RGB888);
    RUN_TEST(test_RGBA8888);
    RUN_TEST(test_text_smoke);
    UNITY_END();
}

void loop()
{
    delay(1000);
}
