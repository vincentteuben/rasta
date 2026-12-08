#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <iomanip>
#include <string>
#include "rasta.h"

class TestDisplay : public Display
{
public:
    std::uint32_t pixels[3][3] = {};
    bool invalid = false;

    void set_pixel(int x, int y, std::uint32_t color) override
    {
        if (x < 0 || x >= 3 || y < 0 || y >= 3)
        {
            invalid = true;
            return;
        }
        pixels[y][x] = color;
    }

    std::string image() const
    {
        std::ostringstream out;
        out << std::hex << std::uppercase << std::setfill('0');
        for (int y = 0; y < 3; ++y)
        {
            if (y) out << '\n';
            for (int x = 0; x < 3; ++x)
            {
                if (x) out << ' ';
                out << std::setw(6) << pixels[y][x];
            }
        }
        return out.str();
    }
};

int main(int argc, char** argv)
{
    if (argc != 2)
        return 1;

    std::ifstream file(argv[1], std::ios::binary);
    if (!file)
    {
        std::cerr << "Cannot open reference.txt\n";
        return 1;
    }

    const std::string expected((std::istreambuf_iterator<char>(file)),
                               std::istreambuf_iterator<char>());
    TestDisplay display;
    Rasta gfx(display);
    gfx.set_pixel(1, 1, 0x112233);
    const std::string actual = display.image();

    if (display.invalid || actual != expected)
    {
        std::cerr << "FAIL\nExpected:\n" << expected
                  << "\nActual:\n" << actual << '\n';
        return 1;
    }

    std::cout << "PASS\n";
    return 0;
}
