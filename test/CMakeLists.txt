find_package(PNG REQUIRED)
find_package(GTest REQUIRED)

add_executable(test_rasta test.cpp)
target_compile_features(test_rasta PRIVATE cxx_std_17)
target_link_libraries(test_rasta PRIVATE rasta PNG::PNG GTest::Main)

include(GoogleTest)
gtest_discover_tests(test_rasta WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
