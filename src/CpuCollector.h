//
// Created by Henil Patel  on 2026-10-14.
//

#pragma once

#include "CpuMath.h"

struct CpuMetrics
{
    double totalPercent = 0.0;
};

class CpuCollector
{
public:
    CpuMetrics sample();

private:
    CpuTicks previous_{};
    bool firstSample_ = true;
};
