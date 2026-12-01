//
// Pure CPU-usage calculations, kept free of macOS API calls so they can be
// unit tested with synthetic counter values.
//

#pragma once

#include <cstdint>
#include <optional>

// Cumulative system-wide CPU tick counters, as reported by HOST_CPU_LOAD_INFO.
struct CpuTicks
{
    std::uint64_t user = 0;
    std::uint64_t system = 0;
    std::uint64_t idle = 0;
    std::uint64_t nice = 0;
};

// System-wide CPU usage (0-100%) between two consecutive tick readings.
// Returns std::nullopt when no meaningful percentage exists: no ticks elapsed,
// or any counter went backwards (counter reset/wrap), which would otherwise
// underflow the unsigned subtraction and produce a huge bogus value.
std::optional<double> computeCpuPercent(const CpuTicks& previous, const CpuTicks& current);

// Per-process CPU usage where 100% means one fully utilised logical CPU
// (a multi-threaded process can exceed 100%).
// Returns std::nullopt when elapsed time is not positive or the counter went
// backwards (e.g. a reused PID belonging to a different process).
std::optional<double> computeProcessCpuPercent(std::uint64_t previousTicks,
                                               std::uint64_t currentTicks, double elapsedSeconds,
                                               double nanosecondsPerTick);
