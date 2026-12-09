
#include "ShortageAnalyzer.h"
#include <algorithm>

// Calculate water shortage
double ShortageAnalyzer::calculateShortage(const ResidentialArea& area)
{
    double shortage = area.getRequiredWater() - area.getAllocatedWater();

    if (shortage < 0)
    {
        return 0;
    }

    return shortage;
}

// Rank areas according to highest shortage
void ShortageAnalyzer::rankAreas(std::vector<ResidentialArea>& areas)
{
    std::sort(areas.begin(), areas.end(),
        [](const ResidentialArea& a, const ResidentialArea& b)
        {
            return ShortageAnalyzer::calculateShortage(a) >
                ShortageAnalyzer::calculateShortage(b);
        });
}
