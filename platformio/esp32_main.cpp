#include "esp32_benchmark.h"

void setup()
{
    Serial.begin(115200);
    delay(2500);
    Serial.printf("RASTA - %s - %u MHz\n", ESP.getChipModel(), ESP.getCpuFreqMHz());
}

void loop()
{
    using F = Display::PixelFormat;
    bool passed = true;
    passed = benchmark_format(F::BPP1, "BPP1", 0, 1) && passed;
    passed = benchmark_format(F::BPP2, "BPP2", 0, 3) && passed;
    passed = benchmark_format(F::BPP4, "BPP4", 0, 0xF) && passed;
    passed = benchmark_format(F::BPP8, "BPP8", 0, 0xFF) && passed;
    passed = benchmark_format(F::RGB565, "RGB565", 0, 0xFFFF) && passed;
    passed = benchmark_format(F::RGB888, "RGB888", 0, 0xFFFFFF) && passed;
    passed = benchmark_format(F::RGBA8888, "RGBA8888", 0x000000FFu, 0xFFFFFFFFu) && passed;
    Serial.println(passed ? "RASTA benchmark PASS" : "RASTA benchmark FAIL");
    // Run once at boot. Send 'p' to repeat without reflashing.
    for (;;)
    {
        if (Serial.available() && Serial.read() == 'p') break;
        delay(50);
    }
}
