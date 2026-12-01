cmake_minimum_required(VERSION 3.24)
project(Watch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Needed by clang-tidy (and handy for editors).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WATCH_BUILD_TESTS "Build the Watch unit tests" ON)

# Core monitoring code, shared by the executable and the tests.
add_library(watch_core STATIC
        src/CpuMath.cpp
        src/CpuMath.h
        src/CpuCollector.cpp
        src/CpuCollector.h
        src/MemoryCollector.cpp
        src/MemoryCollector.h
        src/ProcessEnumerator.cpp
        src/ProcessEnumerator.h
        src/ProcessCpuCollector.cpp
        src/ProcessCpuCollector.h
        src/SystemSnapshot.cpp
        src/SystemSnapshot.h
        src/SystemMonitor.cpp
        src/SystemMonitor.h)
target_include_directories(watch_core PUBLIC src)

add_executable(Watch src/main.cpp)
target_link_libraries(Watch PRIVATE watch_core)

if (WATCH_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(watch_tests tests/CpuMathTest.cpp)
    target_link_libraries(watch_tests PRIVATE watch_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(watch_tests)
endif ()
