find_package(PNG REQUIRED)
find_package(GTest REQUIRED)

add_executable(test_rasta
    BPP1/set_pixel.cpp
    BPP1/line.cpp
    BPP1/line_aa.cpp
    BPP2/set_pixel.cpp
    BPP2/line.cpp
    BPP2/line_aa.cpp
    BPP4/set_pixel.cpp
    BPP4/line.cpp
    BPP4/line_aa.cpp
    BPP8/set_pixel.cpp
    BPP8/line.cpp
    BPP8/line_aa.cpp
    RGB565/set_pixel.cpp
    RGB565/line.cpp
    RGB565/line_aa.cpp
    RGB888/set_pixel.cpp
    RGB888/line.cpp
    RGB888/line_aa.cpp
    RGBA8888/set_pixel.cpp
    RGBA8888/line.cpp
    RGBA8888/line_aa.cpp
)
target_include_directories(test_rasta PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(test_rasta PRIVATE cxx_std_17)
target_link_libraries(test_rasta PRIVATE rasta PNG::PNG GTest::Main)

include(GoogleTest)
gtest_discover_tests(test_rasta WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
