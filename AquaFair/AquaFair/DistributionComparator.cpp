#include "DistributionComparator.h"
#include <iostream>

using namespace std;

void DistributionComparator::compareDistributions(
    const vector<ResidentialArea>& equalAreas,
    const vector<ResidentialArea>& priorityAreas)
{
    double equalShortage = 0;
    double priorityShortage = 0;

    for (const ResidentialArea& area : equalAreas)
    {
        double shortage =
            area.getRequiredWater() - area.getAllocatedWater();

        if (shortage > 0)
            equalShortage += shortage;
    }

    for (const ResidentialArea& area : priorityAreas)
    {
        double shortage =
            area.getRequiredWater() - area.getAllocatedWater();

        if (shortage > 0)
            priorityShortage += shortage;
    }

    cout << "\n--- Distribution Comparison ---" << endl;

    cout << "Total Shortage (Equal): "
        << equalShortage << " litres" << endl;

    cout << "Total Shortage (Priority): "
        << priorityShortage << " litres" << endl;

    if (equalShortage < priorityShortage)
        cout << "Equal Distribution is more effective." << endl;

    else if (priorityShortage < equalShortage)
        cout << "Priority Distribution is more effective." << endl;

    else
        cout << "Both methods have equal total shortage." << endl;
}