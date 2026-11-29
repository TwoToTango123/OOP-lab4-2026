cmake_minimum_required(VERSION 3.20)
project(lab04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)
option(ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(electronics src/device.cpp src/device_collection.cpp)
target_include_directories(electronics PUBLIC include)

add_executable(lab04 src/main.cpp)
target_link_libraries(lab04 PRIVATE electronics)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab04_tests tests/test_electronics.cpp)
target_link_libraries(lab04_tests PRIVATE electronics GTest::gtest_main)
add_test(NAME lab04_tests COMMAND lab04_tests)
