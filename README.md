![RASTA crown — RGBA8888 acceptance render](test/RGBA8888/acceptance.png)

# RASTA

One pixel. One love. Any display.

A minimal, portable C++ 2D graphics library. No platform dependencies.

## Build and test

PlatformIO is the primary development environment. The library remains portable C++11, independent of PlatformIO and hardware. Open the repository root in VS Code.

### Desktop (Windows, Linux, macOS)

Install PlatformIO Core 6.2.0 and a recent GCC-compatible C++ compiler on PATH (MinGW-w64 on Windows, system compiler on Linux/macOS). GoogleTest is installed by PlatformIO. The PNG-only stb_image decoder is vendored in `test/vendor/`, so no libpng or zlib installation is needed.

```sh
pio run -e native
pio test -e native -v
```

The native build produces the example. Native tests compile the existing per-format source files directly and use their unchanged PNG references. To run correctness before benchmarks:

```sh
pio test -e native -v -a "--gtest_filter=-*.performance"
pio test -e native -v -a "--gtest_filter=*.performance"
```

### Embedded benchmarks (ESP32 and AVR)

Use pioarduino Core 6.2.0 (the pinned pioarduino Arduino platform is the same as in KEHMRA). Install it instead of upstream PlatformIO Core in an isolated Python environment if required; do not install both cores into the same environment.

| Environment | Board | CPU |
| --- | --- | --- |
| esp32 | ESP32 Dev Module | Xtensa LX6 |
| esp32c3 | ESP32-C3 DevKitM-1 | RISC-V |
| esp32s3 | ESP32-S3 DevKitC-1 | Xtensa LX7 |
| esp32p4 | M5Stack Tab5 | RISC-V |
| uno | Arduino Uno R3 / ATmega328P | 8-bit AVR |

```sh
pio run -e esp32s3 -t upload
pio device monitor -e esp32s3
```

At boot the standalone firmware runs all 84 measurements and prints the chip, CPU frequency, counts and PASS/FAIL over serial (115200). Send lowercase `p` to repeat. The C3 and S3 defaults use native USB CDC; change the USB flags if your board uses a UART bridge. No display, Wi-Fi or PSRAM is required. The same test-only MemoryDisplay, geometry, colors, batch sizes and one-second steady-clock loop are shared with the host tests. The largest framebuffer is 16 KiB; the allocation uses the board's normal heap. A short scheduler yield between measurements is not timed.

Alternatively, run the Unity-wrapped benchmark suites on a connected board:

```sh
pio test -e esp32s3 -v
```

GitHub Actions runs all native correctness and performance tests on Windows, Linux and macOS, builds the standalone benchmark and Unity test firmware for all four ESP32 environments and the Arduino Uno, and checks both CMake and the independent Clang shell build on Linux. Embedded measurements require physical boards; CI does not simulate or claim embedded FPS.

### Arduino Uno (ATmega328P, 16 MHz, 2 KiB SRAM)

```sh
pio run -e uno -t upload
pio device monitor -e uno
# Or: pio test -e uno -v
```

All twelve primitives and seven pixel formats run using the shared benchmark with a 12x12 framebuffer (fixed 576-byte storage, no heap allocation for the framebuffer). Coordinates are scaled by 12/64 and truncated to integers, the one-second timer uses wrap-safe Arduino `micros()`, and counters are 32-bit. The board uses the Arduino AVR toolchain's `-Os` optimization to conserve flash. The benchmark reports its actual canvas size and CPU frequency; send `p` to repeat. The other targets keep the original 64x64 workload and timer. Counts from different canvas sizes are not directly comparable for size-dependent operations. AVR's default 32-bit double also differs from the wider floating-point precision on other targets. The Uno firmware is a performance/clipping smoke test, not the PNG acceptance suite.

The core uses C standard headers and small internal helpers instead of relying on the C++ standard library headers missing from AVR-GCC. Its API, rasterization algorithm and dependencies are otherwise unchanged.

### iPad / a-Shell (or native Clang without PlatformIO)

```sh
sh build.sh
```

This continues to compile the original library and GoogleTest suites directly with Clang. It downloads pinned GoogleTest 1.17.0 on first run; the PNG decoder is now included in the repository. No PlatformIO, CMake, libpng or zlib installation is required. The existing WASI split linking, object cache, local scratch directory and recovery logic are preserved. Correctness/acceptance tests precede performance tests.

### CMake (external users)

CMake is still supported. Install GoogleTest for tests (for example `sudo apt install libgtest-dev` on Debian/Ubuntu). The PNG decoder is bundled. Only tests require C++17 and GoogleTest; build just the C++11 library and example with `-DBUILD_TESTING=OFF`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Contract

Implement `Display::set_pixel()`, `Display::get_pixel()` and `Display::pixels()`, and pass a display by reference to Rasta.

```cpp
Rasta gfx(display);
gfx.set_pixel(1, 1, 0x112233); // RGB888
```

The display has immutable positive resolution and pixel format. Coordinates are zero-based, origin top left. The display must outlive Rasta and owns its framebuffer and clipping. Rasta uses native pixel values and never allocates or directly accesses a framebuffer. `get_pixel()` returns the native pixel value, or zero out of bounds.

Framebuffer layout: row-major, tightly packed across rows (no row padding). Sub-byte samples are MSB first. Multi-byte pixels store the most significant byte first, including RGB565. The buffer must remain readable for the display lifetime; its contents may change when drawing. Its minimum size in bytes is ceil(width * height * bpp / 8).

Native pixel values:
- BPP1/BPP2/BPP4/BPP8: unsigned grayscale samples (0 through 2^bpp - 1).
- RGB565: packed 5/6/5-bit RGB (16-bit value).
- RGB888: 0xRRGGBB.
- RGBA8888: 0xRRGGBBAA, straight alpha.

### Hardware Acceleration Interface

Drivers may override `Display::fill_span(x,y,w,color)`, `Display::fill_rect(x,y,w,h,color)` and `Display::clear(color)` for burst writes, DMA or other hardware acceleration. Default implementations fall back from clear to rectangle to horizontal span to set_pixel, so existing display implementations remain source-compatible. Rebuild consumers of the changed virtual interface.

Bulk operations receive in-bounds coordinates and positive pixel counts; Rasta clips before delegating. Like set_pixel, they replace pixels in the native format, including alpha. Overrides must preserve framebuffer/readback coherence and drawing order. Rasta delegates clear, filled rectangles and horizontal rectangle edges; other rasterizers are unchanged.

## Graphics primitives

All public coordinates and radii are integers. Colors use the native display format.

- `set_pixel`, `line`, `line_aa`
- `clear(color)`, `rect(x,y,w,h,color)`, `fill_rect(x,y,w,h,color)`: width and height are pixel counts; non-positive sizes do nothing.
- `circle(x,y,r,color)`, `circle_aa`, `fill_circle`, `fill_circle_aa`: integer center, radius in pixels. Negative radius does nothing; zero draws one pixel. Outline uses a one-pixel annulus centered at radius r; fill uses a disk of radius r.
- `triangle(x1,y1,x2,y2,x3,y3,color)`, `fill_triangle`: inclusive edges, either vertex winding; degenerate triangles draw their edges.

Rectangles, circles and nondegenerate filled triangles clip to the display. Triangle outlines and degenerate triangles use the existing line behavior (display owns clipping). Non-AA operations replace pixels, including native RGBA. AA operations share the existing 8x8 coverage and native-channel/straight-alpha blending. Circle AA samples only boundary pixels; large-shape and embedded hardware performance are not yet benchmarked.

## Text Interface

```cpp
#include "rasta.h"
#include "system_font.h"

gfx.text(10, 10, "Hello RASTA!", 0xFFFF, font_system, 2); // RGB565
int width = gfx.text_width("Hello RASTA!", font_system, 2);
int height = gfx.text_height(font_system, 2);
```

The optional original TISNATOS system font was hand-drawn by Vincent Teuben and contributed to RASTA in December 2026. Its 95 printable ASCII glyphs use an 8-pixel-high, 448-pixel-wide, 1-bit atlas and a 95-byte advance table: exactly 543 bytes of raw font data. It is not linked unless included by an application. AVR stores the arrays in PROGMEM.

`Font` is a read-only descriptor for tightly packed MSB-first 1/2/4/8-bit alpha masks, either one proportional glyph row (cell_width = 0) or a grid of fixed cells with optional proportional advances. The caller owns the font data and its lifetime. Set flash = true on AVR only for PROGMEM data and widths. Transparent background, integer scaling, clipping, native channel blending and straight-alpha RGBA source-over are supported without allocation or floating-point math. Unsupported characters fall back to '?' when present; CR is ignored and LF begins a new line. `text_width` measures the maximum line advance; `text_height` returns the single-line height. Invalid fonts or nonpositive scales are ignored; measurements saturate at INT_MAX.

## Tests

Each format has a separate GoogleTest suite and a 3x3 PNG reference in `test/<format>/set_pixel.png`. The RGB888 reference is unchanged. The shared memory display starts at zero (transparent black for RGBA8888, black otherwise). The comparison helper decodes the native buffer to RGBA and compares every pixel, including alpha. RGB565 expands channels by bit replication; grayscale scales linearly to 0..255.

Each format also has a `line` test that draws four white lines on an opaque black 64x64 canvas and compares all pixels with `test/<format>/line.png`. RGBA8888 initializes the background to opaque black before drawing. PNG stores RGB565 references as decoded RGB888. `line()` uses integer Bresenham rasterization with inclusive endpoints and forwards native colors to the display. Clipping remains the display's responsibility.

Each format also has a `line_aa` test with its own 64x64 reference PNG. `line_aa(int x1, int y1, int x2, int y2, uint32_t color)` renders a one-pixel-wide round-capped line using 8x8 coverage samples and clips to the display before reading or writing. It blends directly in native channel precision (straight-alpha source-over for RGBA8888). BPP1 rounds to black or white. The existing `line()` and its references remain unchanged. The public coordinates are integers; subpixel coverage is internal. No gamma correction is performed.

Each new primitive has a 32x32 PNG reference and its own GoogleTest in every pixel-format suite. Shared reference pixels are stored once by Git when identical. Additional tests cover empty rectangles, clipping, zero/negative radii, triangle winding and blending over existing color.

The memory display and PNG helper are test-only. Production display backends are not implemented yet. PlatformIO entrypoints are isolated under `platformio/`; the original `test/<format>/` layout and all PNG references are retained.

## Acceptance and performance

Every pixel-format suite has two additional headless GoogleTests:

- `acceptance`: a 512x512 crown logo (`test/<format>/acceptance.png`), drawn using `clear`, `fill_triangle` and `fill_circle_aa`, with the original system-font RASTA wordmark in the free lower-left area using `text`, plus the original 192x144 all-primitive grid (`test/<format>/primitive_grid.png`) covering all 12 primitives. The crown body is tessellated into triangles and the three colored jewels use native colors (luminance-quantized on grayscale displays). Its reference is independently computed from the polygon and circle coverage; the grid references are unchanged. Both are compared pixel by pixel.
- `performance`: each of the 12 public drawing functions is called for approximately one second on a 64x64 MemoryDisplay. Fixed geometry and alternating native black/white colors are used; allocation, initial clear, printing and PNG handling are outside the timed interval. Counts include loop and timer overhead; batching reduces timer overhead for cheap operations. There are no machine-dependent minimum performance thresholds.

Original primitive-grid tiles, left to right:

| Row | 1 | 2 | 3 | 4 |
| --- | --- | --- | --- | --- |
| 1 | clear (black tile) | set_pixel | line | line_aa |
| 2 | rect | fill_rect | circle | circle_aa |
| 3 | fill_circle | fill_circle_aa | triangle | fill_triangle |

Run all acceptance tests or print the performance results with a Release build:

```sh
ctest --test-dir build -C Release -R acceptance --output-on-failure
ctest --test-dir build -C Release -R performance -V -j 1
```

The seven text PNG tests exercise the complete printable ASCII range, scaling, clipping, line breaks and fallback. Shared text edge tests cover metrics, invalid input, multi-row atlases, all mask depths and all target formats. Embedded Unity tests additionally exercise the system font and metrics on the 12x12 RGBA framebuffer, including AVR flash reads. The original 12-operation benchmark is unchanged.

All seven performance tests take about 84 seconds in total (12 seconds per format). Run serially for comparable measurements. Results describe the host CPU and test MemoryDisplay, not hardware display throughput. CI prints the performance output for each platform.

### Shell build progress

`sh build.sh` prints a numbered progress line for each translation unit and caches completed objects. GoogleTest is built as separate source files at `-O0` to reduce compile time; RASTA and the benchmark code retain `-O3`. The WASI compile-only commands suppress the unused linker-input warning category (a-Shell injects `-lunwind`); other warnings remain enabled. To force a clean rebuild, run `rm -rf build/shell/obj` and then `sh build.sh`.

All test hosts now use the same pinned PNG-only stb_image decoder (v2.30, upstream commit 013ac3beddff3dbffafd5177e7972067cd2b5083, license included). This avoids libpng/zlib installations and unsupported WASI setjmp/longjmp calls. References and decoded RGBA comparison are unchanged. The decoder is never built into the production library or embedded performance firmware.

### a-Shell linker memory workaround

WASI links eight smaller executables (one for each of the seven formats and one for the shared primitive edge tests) individually. On a-Shell, each link stages the cached objects in a temporary local directory outside the Working Copy File Provider, uses the original WASI linker flags, and records the verbose linker invocation under `build/shell/link-*.log`. On failure the log is printed; the object cache remains intact. Successful objects and links are cached. Existing objects from the preceding build script are reused because compiler flags are unchanged; later changes to the compile configuration invalidate the object cache. All correctness and acceptance tests run before any performance suite, and any failing test produces a nonzero script exit status. Native builds continue to link one executable. If a-Shell crashes, fully close and reopen it, then rerun `sh build.sh` to resume. To force a full rebuild use `rm -rf build/shell/obj build/shell/tests-*.wasm`.
