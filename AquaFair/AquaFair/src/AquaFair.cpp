#include <iostream>
#include <vector>

#include "WaterTank.h"
#include "WaterSupply.h"
#include "../WaterRequest.h"
#include "../RequestManager.h"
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

    // Emergency Water Request
    ResidentialArea area(1, "Area A", 1000, 700, 400);

    WaterRequest request(
        1, 1, "Area A", 200,
        "Emergency water shortage",
        UrgencyLevel::High
    );

    double availableWater = supply.getTotalAvailable();

    bool valid = RequestManager::validateRequest(
        request, area, availableWater
    );

    if (valid)
        cout << "\nRequest is valid!" << endl;
    else
        cout << "\nRequest is invalid!" << endl;

    if (valid)
    {
        bool approved = RequestManager::reviewRequest(
            request, area, availableWater, true
        );

        if (approved)
            cout << "Admin approved the request!" << endl;
        else
            cout << "Admin rejected the request!" << endl;

        if (request.getStatus() == RequestStatus::Approved)
            cout << "Request Status: Approved" << endl;
        else if (request.getStatus() == RequestStatus::Rejected)
            cout << "Request Status: Rejected" << endl;
        else
            cout << "Request Status: Pending" << endl;

        cout << "Updated Allocated Water: "
            << area.getAllocatedWater() << " litres" << endl;

        cout << "Remaining Available Water: "
            << availableWater << " litres" << endl;
    }

    // Residential Areas and Shortage Ranking
    vector<ResidentialArea> areas;

    areas.push_back(ResidentialArea(1, "Area A", 1000, 700, 400));
    areas.push_back(ResidentialArea(2, "Area B", 1500, 900, 400));
    areas.push_back(ResidentialArea(3, "Area C", 800, 500, 400));

    ShortageAnalyzer::rankAreas(areas);

    cout << "\n--- Water Shortage Ranking ---" << endl;

    for (const ResidentialArea& residentialArea : areas)
    {
        cout << "Area: " << residentialArea.getName() << endl;

        cout << "Shortage: "
            << ShortageAnalyzer::calculateShortage(residentialArea)
            << " litres" << endl;

        cout << "----------------------" << endl;
    }

    return 0;
}