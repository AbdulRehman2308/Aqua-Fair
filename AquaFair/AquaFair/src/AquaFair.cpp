
#include <iostream>
#include <vector>

#include "WaterTank.h"
#include "WaterSupply.h"
#include "../ResidentialArea.h"
#include "../ShortageAnalyzer.h"

using namespace std;

int main()
{
    // Water Supply
    WaterSupply supply("Main Water Reservoir", 800, 1000);

    cout << "Water Source: " << supply.getSourceName() << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;

    cout << "Tank Capacity: " << supply.getTank().getCapacity() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;

    supply.reduceSupply(20);

    cout << "\nAfter 20% Supply Reduction:" << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;


    // Residential Areas
    vector<ResidentialArea> areas;

    areas.push_back(ResidentialArea(1, "Area A", 1000, 700, 400));
    areas.push_back(ResidentialArea(2, "Area B", 1500, 900, 400));
    areas.push_back(ResidentialArea(3, "Area C", 800, 500, 400));


    // Calculate and Rank Shortages
    ShortageAnalyzer::rankAreas(areas);

    cout << "\n--- Water Shortage Ranking ---" << endl;

    for (const ResidentialArea& area : areas)
    {
        cout << "Area: " << area.getName() << endl;

        cout << "Shortage: "
            << ShortageAnalyzer::calculateShortage(area)
            << " litres" << endl;

        cout << "----------------------" << endl;
    }

    return 0;
}
