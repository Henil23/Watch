//
// Created by Henil Patel  on 2026-11-21.
//

#pragma once

#include <chrono>
#include <vector>

#include "CpuCollector.h"
#include "MemoryCollector.h"
#include "ProcessEnumerator.h"

// Represents the complete system state at a particular moment.
struct SystemSnapshot
{
    std::chrono::system_clock::time_point timestamp;

    CpuMetrics cpu;
    MemoryMetrics memory;

    std::vector<ProcessInfo> processes;
};
