#pragma once

#include "ResidentialArea.h"
#include <vector>

class WaterDistributor
{
public:
    static void equalDistribution(
        std::vector<ResidentialArea>& areas,
        double availableWater);

    static void priorityDistribution(
        std::vector<ResidentialArea>& areas,
        double availableWater);
};
