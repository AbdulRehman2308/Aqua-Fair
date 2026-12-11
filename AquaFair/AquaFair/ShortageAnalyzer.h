
#pragma once
#include "ResidentialArea.h"
#include <vector>

class ShortageAnalyzer
{
public:
    static double calculateShortage(const ResidentialArea& area);

    static void rankAreas(std::vector<ResidentialArea>& areas);
};
