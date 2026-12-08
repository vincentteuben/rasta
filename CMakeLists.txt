cmake_minimum_required(VERSION 3.16)
project(rasta LANGUAGES CXX)

add_library(rasta src/rasta.cpp)
target_include_directories(rasta PUBLIC include)
target_compile_features(rasta PUBLIC cxx_std_11)

add_executable(example examples/main.cpp)
target_link_libraries(example PRIVATE rasta)

include(CTest)
if(BUILD_TESTING)
    find_package(PNG REQUIRED)
    add_executable(test_rasta test/test.cpp)
    target_link_libraries(test_rasta PRIVATE rasta PNG::PNG)
    add_test(NAME set_pixel COMMAND test_rasta ${CMAKE_CURRENT_SOURCE_DIR}/test/reference.png)
endif()
