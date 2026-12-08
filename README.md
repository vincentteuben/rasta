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

Run the example: `./build/example` (Linux/macOS) or `build/Release/example.exe` (Visual Studio).

## Contract

Implement `Display::set_pixel(int x, int y, std::uint32_t color)` and pass the display by reference to `Rasta`.

```cpp
Rasta gfx(display);
gfx.set_pixel(1, 1, 0x112233);
```

Coordinates are zero-based, with the origin at the top left. The color is passed unchanged; the first test uses 0xRRGGBB. The display must outlive Rasta and owns its framebuffer, bounds handling and pixel-format conversion. Rasta does not allocate or access a framebuffer.

The GoogleTest case `RGB888.set_pixel` uses a black 3x3 RGB framebuffer and compares every pixel with the decoded RGB image in `test/RGB888/set_pixel.png`. Only the test executable links to GoogleTest and libpng. All test configuration lives in `test/CMakeLists.txt`.

1 BPP, 4 BPP, RGB565 and 32-bit display backends are future work. No pixel-format conversion or other drawing primitives are implemented yet.
