
#pragma once
#include "ResidentialArea.h"
#include <vector>
#include <string>

class ShortageAnalyzer
{
public:
    static double calculateShortage(const ResidentialArea& area);

    static double calculateCoveragePercentage(const ResidentialArea& area);

    static double calculateShortagePercentage(const ResidentialArea& area);

    static std::string getSeverityLevel(const ResidentialArea& area);

    static void rankAreas(std::vector<ResidentialArea>& areas);
};
