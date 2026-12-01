//
// Created by Henil Patel  on 2026-11-21.
//


#include "SystemMonitor.h"

SystemSnapshot SystemMonitor::sample()
{
    SystemSnapshot snapshot;

    // Record when the system snapshot was captured.
    snapshot.timestamp = std::chrono::system_clock::now();

    // Collect system-wide resource statistics.
    snapshot.cpu = cpuCollector_.sample();
    snapshot.memory = memoryCollector_.sample();

    // Discover running processes.
    snapshot.processes = processEnumerator_.enumerate();

    // Calculate CPU utilization for individual processes.
    // The collector maintains previous samples internally.
    processCpuCollector_.update(snapshot.processes);

    return snapshot;
}
