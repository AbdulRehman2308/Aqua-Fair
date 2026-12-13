
#include "DistributionComparator.h"
#include <iostream>

using namespace std;

void DistributionComparator::compareDistributions(
    const vector<ResidentialArea>& equalAreas,
    const vector<ResidentialArea>& priorityAreas)
{
    double equalShortage = 0;
    double priorityShortage = 0;

    double equalAllocated = 0;
    double priorityAllocated = 0;

    double totalRequired = 0;

    cout << "\n--- Distribution Comparison ---" << endl;

    cout << "\nAREA-WISE COMPARISON" << endl;

    for (const ResidentialArea& equalArea : equalAreas)
    {
        double required = equalArea.getRequiredWater();
        double equalWater = equalArea.getAllocatedWater();

        double priorityWater = 0;

        for (const ResidentialArea& priorityArea : priorityAreas)
        {
            if (priorityArea.getId() == equalArea.getId())
            {
                priorityWater = priorityArea.getAllocatedWater();
                break;
            }
        }

        double shortageEqual = required - equalWater;
        double shortagePriority = required - priorityWater;

        if (shortageEqual < 0)
            shortageEqual = 0;

        if (shortagePriority < 0)
            shortagePriority = 0;

        cout << "\nArea: " << equalArea.getName() << endl;

        cout << "Equal Allocation: "
            << equalWater << " litres" << endl;

        cout << "Priority Allocation: "
            << priorityWater << " litres" << endl;

        cout << "Equal Shortage: "
            << shortageEqual << " litres" << endl;

        cout << "Priority Shortage: "
            << shortagePriority << " litres" << endl;

        totalRequired += required;

        equalAllocated += equalWater;
        priorityAllocated += priorityWater;

        equalShortage += shortageEqual;
        priorityShortage += shortagePriority;
    }

    double equalCoverage = 0;
    double priorityCoverage = 0;

    if (totalRequired > 0)
    {
        equalCoverage =
            ((totalRequired - equalShortage) / totalRequired) * 100;

        priorityCoverage =
            ((totalRequired - priorityShortage) / totalRequired) * 100;
    }

    cout << "\n--- EQUAL DISTRIBUTION SUMMARY ---" << endl;

    cout << "Total Allocated Water: "
        << equalAllocated << " litres" << endl;

    cout << "Total Shortage: "
        << equalShortage << " litres" << endl;

    cout << "Coverage Percentage: "
        << equalCoverage << "%" << endl;

    cout << "\n--- PRIORITY DISTRIBUTION SUMMARY ---" << endl;

    cout << "Total Allocated Water: "
        << priorityAllocated << " litres" << endl;

    cout << "Total Shortage: "
        << priorityShortage << " litres" << endl;

    cout << "Coverage Percentage: "
        << priorityCoverage << "%" << endl;

    cout << "\n--- FINAL RESULT ---" << endl;

    if (equalShortage < priorityShortage)
        cout << "Equal Distribution has less total shortage." << endl;

    else if (priorityShortage < equalShortage)
        cout << "Priority Distribution has less total shortage." << endl;

    else
        cout << "Both methods have equal total shortage." << endl;

    cout << "Both methods distribute water differently among areas." << endl;
}
