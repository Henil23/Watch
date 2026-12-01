#include "CpuMath.h"

#include <gtest/gtest.h>

// ---- System-wide CPU percentage -------------------------------------------

TEST(ComputeCpuPercent, HalfBusy)
{
    const CpuTicks prev{.user = 100, .system = 50, .idle = 1000, .nice = 0};
    const CpuTicks cur{.user = 150, .system = 100, .idle = 1100, .nice = 0};

    // active delta = 50 + 50 = 100, total delta = 200
    const auto percent = computeCpuPercent(prev, cur);
    ASSERT_TRUE(percent.has_value());
    EXPECT_DOUBLE_EQ(*percent, 50.0);
}

TEST(ComputeCpuPercent, NiceTicksCountAsActive)
{
    const CpuTicks prev{};
    const CpuTicks cur{.user = 0, .system = 0, .idle = 75, .nice = 25};

    EXPECT_DOUBLE_EQ(computeCpuPercent(prev, cur).value(), 25.0);
}

TEST(ComputeCpuPercent, FullyIdleIsZero)
{
    const CpuTicks prev{.user = 10, .system = 10, .idle = 10, .nice = 10};
    const CpuTicks cur{.user = 10, .system = 10, .idle = 510, .nice = 10};

    EXPECT_DOUBLE_EQ(computeCpuPercent(prev, cur).value(), 0.0);
}

TEST(ComputeCpuPercent, FullyBusyIsHundred)
{
    const CpuTicks prev{};
    const CpuTicks cur{.user = 300, .system = 200, .idle = 0, .nice = 0};

    EXPECT_DOUBLE_EQ(computeCpuPercent(prev, cur).value(), 100.0);
}

TEST(ComputeCpuPercent, NoElapsedTicksIsUnknown)
{
    const CpuTicks same{.user = 5, .system = 5, .idle = 5, .nice = 5};

    EXPECT_FALSE(computeCpuPercent(same, same).has_value());
}

TEST(ComputeCpuPercent, CounterGoingBackwardsIsUnknownNotHuge)
{
    // Regression: unsigned subtraction used to wrap around here.
    const CpuTicks prev{.user = 1000, .system = 500, .idle = 9000, .nice = 0};
    const CpuTicks cur{.user = 10, .system = 600, .idle = 9100, .nice = 0};

    EXPECT_FALSE(computeCpuPercent(prev, cur).has_value());
}

// ---- Per-process CPU percentage -------------------------------------------

TEST(ComputeProcessCpuPercent, OneCoreForOneSecondIsHundred)
{
    // 1e9 ticks at 1 ns/tick = 1 CPU-second over 1 wall-second.
    const auto percent = computeProcessCpuPercent(0, 1'000'000'000, 1.0, 1.0);
    ASSERT_TRUE(percent.has_value());
    EXPECT_DOUBLE_EQ(*percent, 100.0);
}

TEST(ComputeProcessCpuPercent, MultiThreadedCanExceedHundred)
{
    // 3 CPU-seconds in 1.5 wall-seconds = 200%.
    EXPECT_DOUBLE_EQ(computeProcessCpuPercent(0, 3'000'000'000, 1.5, 1.0).value(), 200.0);
}

TEST(ComputeProcessCpuPercent, AppliesTimebaseConversion)
{
    // Apple Silicon timebase: 125/3 ns per tick. 24e6 ticks = 1 s.
    const double nsPerTick = 125.0 / 3.0;
    EXPECT_NEAR(computeProcessCpuPercent(0, 24'000'000, 2.0, nsPerTick).value(), 50.0, 1e-9);
}

TEST(ComputeProcessCpuPercent, NonPositiveElapsedIsUnknown)
{
    EXPECT_FALSE(computeProcessCpuPercent(0, 100, 0.0, 1.0).has_value());
    EXPECT_FALSE(computeProcessCpuPercent(0, 100, -1.0, 1.0).has_value());
}

TEST(ComputeProcessCpuPercent, CounterGoingBackwardsIsUnknown)
{
    // e.g. PID reused by a different, younger process.
    EXPECT_FALSE(computeProcessCpuPercent(5000, 100, 1.0, 1.0).has_value());
}
