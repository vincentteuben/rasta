#include "uno_benchmark.h"

void setup()
{
    Serial.begin(115200);
    delay(2500);
    Serial.print(F("RASTA - ATmega328P - "));
    Serial.print(F_CPU / 1000000UL);
    Serial.println(F(" MHz"));
}

void loop()
{
    using Format = Display::PixelFormat;
    bool passed = true;
    passed = benchmark_format(Format::BPP1, "BPP1", 0, 1) && passed;
    passed = benchmark_format(Format::BPP2, "BPP2", 0, 3) && passed;
    passed = benchmark_format(Format::BPP4, "BPP4", 0, 0xF) && passed;
    passed = benchmark_format(Format::BPP8, "BPP8", 0, 0xFF) && passed;
    passed = benchmark_format(Format::RGB565, "RGB565", 0, 0xFFFF) && passed;
    passed = benchmark_format(Format::RGB888, "RGB888", 0, 0xFFFFFFUL) && passed;
    passed = benchmark_format(Format::RGBA8888, "RGBA8888", 0x000000FFUL, 0xFFFFFFFFUL) && passed;
    if (passed) Serial.println(F("RASTA benchmark PASS"));
    else Serial.println(F("RASTA benchmark FAIL"));
    for (;;)
    {
        if (Serial.available() && Serial.read() == 'p') break;
        delay(50);
    }
}
