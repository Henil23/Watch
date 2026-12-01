//
// Created by Henil Patel  on 2026-11-21.
//

#pragma once

#include "CpuCollector.h"
#include "MemoryCollector.h"
#include "ProcessCpuCollector.h"
#include "ProcessEnumerator.h"
#include "SystemSnapshot.h"

class SystemMonitor
{
public:
    // Collect all current system and process metrics.
    SystemSnapshot sample();

private:
    // Each collector is responsible for one monitoring task.
    CpuCollector cpuCollector_;
    MemoryCollector memoryCollector_;
    ProcessEnumerator processEnumerator_;
    ProcessCpuCollector processCpuCollector_;
};
