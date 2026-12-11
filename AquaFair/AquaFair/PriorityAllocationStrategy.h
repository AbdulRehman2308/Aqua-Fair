
#pragma once

#include "AllocationStrategy.h"
#include "WaterDistributor.h"

class PriorityAllocationStrategy : public AllocationStrategy
{
public:
    void allocate(
        std::vector<ResidentialArea>& areas,
        double availableWater) override
    {
        WaterDistributor::priorityDistribution(areas, availableWater);
    }
};
