
#pragma once

#include "ResidentialArea.h"
#include <vector>

class AllocationStrategy
{
public:
    virtual void allocate(
        std::vector<ResidentialArea>& areas,
        double availableWater) = 0;

    virtual ~AllocationStrategy()
    {
    }
};
