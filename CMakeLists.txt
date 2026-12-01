cmake_minimum_required(VERSION 4.3)
project(Watch)

set(CMAKE_CXX_STANDARD 20)

add_executable(Watch src/main.cpp
        src/CpuCollector.cpp
        src/CpuCollector.h
        src/MemoryCollector.cpp
        src/MemoryCollector.h
        src/ProcessEnumerator.h
        src/ProcessEnumerator.cpp
        src/ProcessCpuCollector.h
        src/ProcessCpuCollector.cpp
        src/SystemSnapshot.cpp
        src/SystemSnapshot.h
        src/SystemMonitor.cpp
        src/SystemMonitor.h)
