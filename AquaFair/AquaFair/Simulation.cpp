#include "Simulation.h"
#include <stdexcept>

int Simulation::simulationRuns = 0;

double Simulation::simulateSupplyReduction(
    WaterSupply& supply,
    double reductionPercentage)
{
    if (reductionPercentage < 0 || reductionPercentage > 100)
    {
        throw std::invalid_argument(
            "Reduction percentage must be between 0 and 100.");
    }

    supply.reduceSupply(reductionPercentage);

    simulationRuns++;

    return supply.getTotalAvailable();
}

int Simulation::getSimulationRuns()
{
    return simulationRuns;
}