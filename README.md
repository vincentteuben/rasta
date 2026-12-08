![RASTA crown — RGBA8888 acceptance render](test/RGBA8888/acceptance.png)

# RASTA

One pixel. One love. Any display.

A minimal, portable C++ 2D graphics library. No platform dependencies.

## Build and test

Tests require GoogleTest and libpng. Install them with `sudo apt install libgtest-dev libpng-dev` (Debian/Ubuntu), `brew install googletest libpng` (macOS), or `vcpkg install gtest:x64-windows libpng:x64-windows` (Windows, configure CMake with the vcpkg toolchain).

Only tests require C++17 and these dependencies. RASTA itself remains C++11 and dependency-free. Configure with `-DBUILD_TESTING=OFF` to build without either test dependency.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

### One-command Clang build (including iPad / a-Shell)

From the repository root:

```sh
sh build.sh
```

This path requires clang/clang++, curl and tar (or Python 3 for extraction), but no CMake or installed test libraries. On the first run it downloads pinned GoogleTest, libpng and zlib source releases into `build/shell/deps`; subsequent runs reuse them. It builds the library and all existing tests directly with Clang, runs correctness and acceptance tests first, then prints the seven performance suites. The script returns a nonzero exit status if either test run fails. The detected compiler target selects native execution or `wasm` for a-Shell/WASI. No iPad-specific changes are made to RASTA itself.

Run the example: `./build/example` (Linux/macOS) or `build/Release/example.exe` (Visual Studio).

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

## Tests

Each format has a separate GoogleTest suite and a 3x3 PNG reference in `test/<format>/set_pixel.png`. The RGB888 reference is unchanged. The shared memory display starts at zero (transparent black for RGBA8888, black otherwise). The comparison helper decodes the native buffer to RGBA and compares every pixel, including alpha. RGB565 expands channels by bit replication; grayscale scales linearly to 0..255.

Each format also has a `line` test that draws four white lines on an opaque black 64x64 canvas and compares all pixels with `test/<format>/line.png`. RGBA8888 initializes the background to opaque black before drawing. PNG stores RGB565 references as decoded RGB888. `line()` uses integer Bresenham rasterization with inclusive endpoints and forwards native colors to the display. Clipping remains the display's responsibility.

Each format also has a `line_aa` test with its own 64x64 reference PNG. `line_aa(int x1, int y1, int x2, int y2, uint32_t color)` renders a one-pixel-wide round-capped line using 8x8 coverage samples and clips to the display before reading or writing. It blends directly in native channel precision (straight-alpha source-over for RGBA8888). BPP1 rounds to black or white. The existing `line()` and its references remain unchanged. The public coordinates are integers; subpixel coverage is internal. No gamma correction is performed.

Each new primitive has a 32x32 PNG reference and its own GoogleTest in every pixel-format suite. Shared reference pixels are stored once by Git when identical. Additional tests cover empty rectangles, clipping, zero/negative radii, triangle winding and blending over existing color.

The memory display and PNG helper are test-only. Production display backends are not implemented yet.

## Acceptance and performance

Every pixel-format suite has two additional headless GoogleTests:

- `acceptance`: a 512x512 crown logo (`test/<format>/acceptance.png`), drawn using only `clear`, `fill_triangle` and `fill_circle_aa`, plus the original 192x144 all-primitive grid (`test/<format>/primitive_grid.png`) covering all 12 primitives. The crown body is tessellated into triangles and the three colored jewels use native colors (luminance-quantized on grayscale displays). Its reference is independently computed from the polygon and circle coverage; the grid references are unchanged. Both are compared pixel by pixel.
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

All seven performance tests take about 84 seconds in total (12 seconds per format). Run serially for comparable measurements. Results describe the host CPU and test MemoryDisplay, not hardware display throughput. CI prints the performance output for each platform.

### Shell build progress

`sh build.sh` prints a numbered progress line for each translation unit and caches completed objects. GoogleTest is built as separate source files at `-O0` to reduce compile time; RASTA and the benchmark code retain `-O3`. The WASI compile-only commands suppress the unused linker-input warning category (a-Shell injects `-lunwind`); other warnings remain enabled. To force a clean rebuild, run `rm -rf build/shell/obj` and then `sh build.sh`.

For a-Shell/WASI, `build.sh` selects a pinned PNG-only stb_image decoder instead of libpng and zlib, avoiding the unsupported setjmp/longjmp calls. It still compares the same decoded RGBA pixels against the same reference files. Native builds retain libpng. No production library changes are required.

### a-Shell linker memory workaround

WASI links eight smaller executables (one for each of the seven formats and one for the shared primitive edge tests) individually. On a-Shell, each link stages the cached objects in a temporary local directory outside the Working Copy File Provider, uses the original WASI linker flags, and records the verbose linker invocation under `build/shell/link-*.log`. On failure the log is printed; the object cache remains intact. Successful objects and links are cached. Existing objects from the preceding build script are reused because compiler flags are unchanged; later changes to the compile configuration invalidate the object cache. All correctness and acceptance tests run before any performance suite, and any failing test produces a nonzero script exit status. Native builds continue to link one executable. If a-Shell crashes, fully close and reopen it, then rerun `sh build.sh` to resume. To force a full rebuild use `rm -rf build/shell/obj build/shell/tests-*.wasm`.
