//
// Pure CPU-usage calculations. See CpuMath.h.
//

#include "CpuMath.h"

std::optional<double> computeCpuPercent(const CpuTicks& previous, const CpuTicks& current)
{
    if (current.user < previous.user || current.system < previous.system ||
        current.idle < previous.idle || current.nice < previous.nice)
    {
        return std::nullopt;
    }

    const std::uint64_t userDelta = current.user - previous.user;
    const std::uint64_t systemDelta = current.system - previous.system;
    const std::uint64_t idleDelta = current.idle - previous.idle;
    const std::uint64_t niceDelta = current.nice - previous.nice;

    const std::uint64_t activeDelta = userDelta + systemDelta + niceDelta;
    const std::uint64_t totalDelta = activeDelta + idleDelta;

    if (totalDelta == 0)
    {
        return std::nullopt;
    }

    return (static_cast<double>(activeDelta) / static_cast<double>(totalDelta)) * 100.0;
}

std::optional<double> computeProcessCpuPercent(std::uint64_t previousTicks,
                                               std::uint64_t currentTicks, double elapsedSeconds,
                                               double nanosecondsPerTick)
{
    if (elapsedSeconds <= 0.0 || currentTicks < previousTicks)
    {
        return std::nullopt;
    }

    const std::uint64_t deltaTicks = currentTicks - previousTicks;
    const double cpuSeconds =
        static_cast<double>(deltaTicks) * nanosecondsPerTick / 1'000'000'000.0;

    return (cpuSeconds / elapsedSeconds) * 100.0;
}
