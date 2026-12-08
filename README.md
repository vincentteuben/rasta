# RASTA

One pixel. One love. Any display.

A minimal, portable C++ 2D graphics library. No platform dependencies.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run the example: `./build/example` (Linux/macOS) or `build/Release/example.exe` (Visual Studio).

## Contract

Implement `Display::set_pixel(int x, int y, std::uint32_t color)` and pass the display by reference to `Rasta`.

```cpp
Rasta gfx(display);
gfx.set_pixel(1, 1, 0x112233);
```

Coordinates are zero-based, with the origin at the top left. The color is passed unchanged; the first test uses 0xRRGGBB. The display must outlive Rasta and owns its framebuffer, bounds handling and pixel-format conversion. Rasta does not allocate or access a framebuffer.

The first headless test uses a black 3x3 RGB framebuffer and compares the complete hexadecimal image byte-for-byte with `test/reference.txt` (no trailing newline).

1 BPP, 4 BPP, RGB565 and 32-bit display backends are future work. No pixel-format conversion or other drawing primitives are implemented yet.
