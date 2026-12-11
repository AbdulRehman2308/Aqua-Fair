
#pragma once

#include "AllocationStrategy.h"
#include "WaterDistributor.h"

class EqualAllocationStrategy : public AllocationStrategy
{
public:
    void allocate(
        std::vector<ResidentialArea>& areas,
        double availableWater) override
    {
        WaterDistributor::equalDistribution(areas, availableWater);
    }
};
