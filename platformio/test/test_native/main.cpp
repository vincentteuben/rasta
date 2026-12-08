#include <gtest/gtest.h>
#include <filesystem>
#include <iostream>

int main(int argc, char** argv)
{
    // Tests have always used paths relative to test/, not the executable.
    namespace fs = std::filesystem;
    if (!fs::exists("BPP1/set_pixel.png"))
    {
        std::error_code error;
        fs::current_path("test", error);
        if (error || !fs::exists("BPP1/set_pixel.png"))
        {
            std::cerr << "Cannot locate RASTA PNG references. Run from the repository root.\n";
            return 1;
        }
    }

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
