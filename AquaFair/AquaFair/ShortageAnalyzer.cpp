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

// Calculate water coverage percentage
double ShortageAnalyzer::calculateCoveragePercentage(const ResidentialArea& area)
{
    if (area.getRequiredWater() <= 0)
    {
        return 0;
    }

    double percentage =
        (area.getAllocatedWater() / area.getRequiredWater()) * 100;

    if (percentage > 100)
    {
        percentage = 100;
    }

    return percentage;
}

// Calculate shortage percentage
double ShortageAnalyzer::calculateShortagePercentage(const ResidentialArea& area)
{
    if (area.getRequiredWater() <= 0)
    {
        return 0;
    }

    return (calculateShortage(area) / area.getRequiredWater()) * 100;
}

// Identify shortage severity
std::string ShortageAnalyzer::getSeverityLevel(const ResidentialArea& area)
{
    double shortagePercentage = calculateShortagePercentage(area);

    if (shortagePercentage == 0)
    {
        return "No Shortage";
    }
    else if (shortagePercentage <= 25)
    {
        return "Low";
    }
    else if (shortagePercentage <= 50)
    {
        return "Medium";
    }
    else if (shortagePercentage <= 75)
    {
        return "High";
    }
    else
    {
        return "Critical";
    }
}

// Rank areas using population, shortage and urgency
void ShortageAnalyzer::rankAreas(std::vector<ResidentialArea>& areas)
{
    if (areas.empty())
    {
        return;
    }

    double maxPopulation = 0;
    double maxShortage = 0;

    // Find maximum population and shortage
    for (const ResidentialArea& area : areas)
    {
        if (area.getPopulation() > maxPopulation)
        {
            maxPopulation = area.getPopulation();
        }

        double shortage = calculateShortage(area);

        if (shortage > maxShortage)
        {
            maxShortage = shortage;
        }
    }

    // Calculate priority score and sort areas
    std::sort(areas.begin(), areas.end(),
        [maxPopulation, maxShortage](const ResidentialArea& a,
            const ResidentialArea& b)
        {
            double populationA = 0;
            double populationB = 0;

            double shortageA = 0;
            double shortageB = 0;

            if (maxPopulation > 0)
            {
                populationA = (double)a.getPopulation() / maxPopulation;
                populationB = (double)b.getPopulation() / maxPopulation;
            }

            if (maxShortage > 0)
            {
                shortageA = calculateShortage(a) / maxShortage;
                shortageB = calculateShortage(b) / maxShortage;
            }

            double urgencyA = 0.66;
            double urgencyB = 0.66;

            if (a.getUrgency() == "Low")
                urgencyA = 0.33;
            else if (a.getUrgency() == "High")
                urgencyA = 1.0;

            if (b.getUrgency() == "Low")
                urgencyB = 0.33;
            else if (b.getUrgency() == "High")
                urgencyB = 1.0;

            double scoreA =
                (0.4 * populationA) +
                (0.3 * shortageA) +
                (0.3 * urgencyA);

            double scoreB =
                (0.4 * populationB) +
                (0.3 * shortageB) +
                (0.3 * urgencyB);

            return scoreA > scoreB;
        });
}