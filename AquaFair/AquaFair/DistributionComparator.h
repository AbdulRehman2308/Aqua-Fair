#pragma once
#include "ResidentialArea.h"
#include <vector>

class DistributionComparator
{
public:
    static void compareDistributions(
        const std::vector<ResidentialArea>& equalAreas,
        const std::vector<ResidentialArea>& priorityAreas);
};