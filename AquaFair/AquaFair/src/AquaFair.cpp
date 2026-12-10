#include <iostream>
#include <vector>
#include "WaterTank.h"
#include "WaterSupply.h"
#include "../ResidentialArea.h"
#include "../WaterDistributor.h"
#include "../DistributionComparator.h"

using namespace std;

int main()
{
    // Water Supply
    WaterSupply supply("Main Water Reservoir", 800, 1000);

    cout << "Water Source: " << supply.getSourceName() << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;

    supply.reduceSupply(20);

    double availableWater = supply.getTotalAvailable();

    cout << "\nAfter 20% Supply Reduction:" << endl;
    cout << "Available Water: " << availableWater << " litres" << endl;

    // Create Residential Areas
    vector<ResidentialArea> areas;

    areas.push_back(ResidentialArea(1, "Area A", 1000, 700, 400));
    areas.push_back(ResidentialArea(2, "Area B", 1500, 900, 400));
    areas.push_back(ResidentialArea(3, "Area C", 800, 500, 400));

    // Separate copies for both methods
    vector<ResidentialArea> equalAreas = areas;
    vector<ResidentialArea> priorityAreas = areas;

    // Equal Distribution
    WaterDistributor::equalDistribution(equalAreas, availableWater);

    cout << "\n--- Equal Distribution ---" << endl;

    for (const ResidentialArea& area : equalAreas)
    {
        cout << area.getName() << ": "
            << area.getAllocatedWater() << " litres" << endl;
    }

    // Priority Distribution
    WaterDistributor::priorityDistribution(priorityAreas, availableWater);

    cout << "\n--- Priority Distribution ---" << endl;

    for (const ResidentialArea& area : priorityAreas)
    {
        cout << area.getName() << ": "
            << area.getAllocatedWater() << " litres" << endl;
    }
    DistributionComparator::compareDistributions(equalAreas, priorityAreas);
    return 0;
}
