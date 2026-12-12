
#include "WaterDistributor.h"
#include <algorithm>

// Equal Distribution
void WaterDistributor::equalDistribution(
    std::vector<ResidentialArea>& areas,
    double availableWater)
{
    if (areas.empty() || availableWater <= 0)
        return;

    while (availableWater > 0.000001)
    {
        int activeAreas = 0;

        for (const ResidentialArea& area : areas)
        {
            double remainingNeed =
                area.getRequiredWater() - area.getAllocatedWater();

            if (remainingNeed > 0.000001)
                activeAreas++;
        }

        if (activeAreas == 0)
            break;

        double waterPerArea = availableWater / activeAreas;
        double distributedWater = 0;

        for (ResidentialArea& area : areas)
        {
            double remainingNeed =
                area.getRequiredWater() - area.getAllocatedWater();

            if (remainingNeed <= 0.000001)
                continue;

            double allocation =
                std::min(waterPerArea, remainingNeed);

            area.setAllocatedWater(
                area.getAllocatedWater() + allocation);

            distributedWater += allocation;
        }

        if (distributedWater <= 0.000001)
            break;

        availableWater -= distributedWater;
    }
}

// Priority Distribution
void WaterDistributor::priorityDistribution(
    std::vector<ResidentialArea>& areas,
    double availableWater)
{
    if (areas.empty() || availableWater <= 0)
        return;

    // Sort areas according to highest shortage
    std::sort(areas.begin(), areas.end(),
        [](const ResidentialArea& a, const ResidentialArea& b)
        {
            double shortageA =
                a.getRequiredWater() - a.getAllocatedWater();

            double shortageB =
                b.getRequiredWater() - b.getAllocatedWater();

            return shortageA > shortageB;
        });

    // Give water to areas with highest shortage first
    for (ResidentialArea& area : areas)
    {
        if (availableWater <= 0.000001)
            break;

        double shortage =
            area.getRequiredWater() - area.getAllocatedWater();

        if (shortage <= 0.000001)
            continue;

        double allocation =
            std::min(shortage, availableWater);

        area.setAllocatedWater(
            area.getAllocatedWater() + allocation);

        availableWater -= allocation;
    }
}
