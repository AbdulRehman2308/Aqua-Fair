
#include "AllocationEngine.h"
#include <stdexcept>

AllocationEngine::AllocationEngine(AllocationStrategy* selectedStrategy)
{
    if (selectedStrategy == nullptr)
    {
        throw std::invalid_argument("Allocation strategy cannot be null.");
    }

    strategy = selectedStrategy;
}

void AllocationEngine::setStrategy(AllocationStrategy* selectedStrategy)
{
    if (selectedStrategy == nullptr)
    {
        throw std::invalid_argument("Allocation strategy cannot be null.");
    }

    strategy = selectedStrategy;
}

void AllocationEngine::executeAllocation(
    std::vector<ResidentialArea>& areas,
    double availableWater)
{
    if (availableWater < 0)
    {
        throw std::invalid_argument("Available water cannot be negative.");
    }

    strategy->allocate(areas, availableWater);
}
