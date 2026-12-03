cmake_minimum_required(VERSION 3.20)

project(UnitTestingDemo)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

add_library(temperature
    src/Temperature.cpp
)

target_include_directories(temperature PUBLIC src)

enable_testing()

add_executable(temperature_tests
    tests/TemperatureTests.cpp
)

target_link_libraries(temperature_tests
    PRIVATE temperature GTest::gtest_main
)

include(GoogleTest)
gtest_add_tests(TARGET temperature_tests)
