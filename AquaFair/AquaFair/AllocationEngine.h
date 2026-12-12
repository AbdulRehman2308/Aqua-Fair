
#pragma once

#include "AllocationStrategy.h"
#include <vector>

class AllocationEngine
{
private:
    AllocationStrategy* strategy;

public:
    AllocationEngine(AllocationStrategy* selectedStrategy);

    void setStrategy(AllocationStrategy* selectedStrategy);

    void executeAllocation(
        std::vector<ResidentialArea>& areas,
        double availableWater);
};
