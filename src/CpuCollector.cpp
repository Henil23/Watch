//
// Created by Henil Patel  on 2026-10-14.
//
#include "CpuCollector.h"

#include <mach/host_info.h>
#include <mach/mach.h>
#include <mach/mach_host.h>

CpuMetrics CpuCollector::sample()
{
    host_cpu_load_info_data_t cpuInfo{};
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;

    // Ask macOS for cumulative CPU tick counts since boot.
    const kern_return_t result = host_statistics(mach_host_self(), HOST_CPU_LOAD_INFO,
                                                 reinterpret_cast<host_info_t>(&cpuInfo), &count);

    // If macOS fails to return CPU information,
    // return an empty/default metrics object for now.
    if (result != KERN_SUCCESS)
    {
        return {};
    }

    const CpuTicks current{
        .user = cpuInfo.cpu_ticks[CPU_STATE_USER],
        .system = cpuInfo.cpu_ticks[CPU_STATE_SYSTEM],
        .idle = cpuInfo.cpu_ticks[CPU_STATE_IDLE],
        .nice = cpuInfo.cpu_ticks[CPU_STATE_NICE],
    };

    // The first reading cannot produce a percentage because CPU usage
    // is calculated from the difference between two samples.
    if (firstSample_)
    {
        previous_ = current;
        firstSample_ = false;
        return {};
    }

    const auto percent = computeCpuPercent(previous_, current);

    // Store the current values so the next sample can compare against them.
    previous_ = current;

    CpuMetrics metrics;
    metrics.totalPercent = percent.value_or(0.0);
    return metrics;
}
