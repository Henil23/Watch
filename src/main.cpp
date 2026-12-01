
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

#include "SystemMonitor.h"

int main()
{
    SystemMonitor monitor;

    constexpr double GiB = 1024.0 * 1024.0 * 1024.0;
    constexpr double MiB = 1024.0 * 1024.0;

    std::cout << "Watch started.\n";

    while (true)
    {
        // Obtain a complete system snapshot.
        auto snapshot = monitor.sample();

        // Sort processes by CPU usage.
        std::sort(
            snapshot.processes.begin(),
            snapshot.processes.end(),
            [](const ProcessInfo& a, const ProcessInfo& b)
            {
                return a.cpuPercent > b.cpuPercent;
            }
        );

        std::cout << "\n========== WATCH ==========\n";
        std::cout << std::fixed << std::setprecision(2);

        std::cout << "System CPU: "
                  << snapshot.cpu.totalPercent << "%\n";

        std::cout << "Memory: "
                  << snapshot.memory.usedBytes / GiB
                  << " / "
                  << snapshot.memory.totalBytes / GiB
                  << " GiB\n";

        std::cout << "Processes: "
                  << snapshot.processes.size() << "\n\n";

        std::cout << std::left
                  << std::setw(8) << "PID"
                  << std::setw(32) << "PROCESS"
                  << std::setw(12) << "CPU (%)"
                  << "RAM (MiB)\n";

        std::cout << std::string(65, '-') << '\n';

        const std::size_t count =
            std::min(snapshot.processes.size(), std::size_t{10});

        for (std::size_t i = 0; i < count; ++i)
        {
            const auto& process = snapshot.processes[i];

            std::cout << std::left
                      << std::setw(8) << process.pid
                      << std::setw(32) << process.name.substr(0, 30)
                      << std::setw(12) << process.cpuPercent
                      << process.residentMemoryBytes / MiB
                      << '\n';
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
