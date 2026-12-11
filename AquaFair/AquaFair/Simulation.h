#pragma once

#include "WaterSupply.h"

class Simulation
{
public:
    static double simulateSupplyReduction(
        WaterSupply& supply,
        double reductionPercentage);
};