#pragma once

#include "WaterSupply.h"

class Simulation
{
private:
    static int simulationRuns;

public:
    static double simulateSupplyReduction(
        WaterSupply& supply,
        double reductionPercentage);

    static int getSimulationRuns();
};