#include <iostream>
#include "WaterTank.h"
#include "WaterSupply.h"
#include "../WaterRequest.h"
#include "../RequestManager.h"
#include "../ResidentialArea.h"

using namespace std;

int main()
{
    WaterSupply supply("Main Water Reservoir", 800, 1000);

    cout << "Water Source: " << supply.getSourceName() << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;

    cout << "Tank Capacity: " << supply.getTank().getCapacity() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;

    supply.reduceSupply(20);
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
    cout << "\nAfter 20% Supply Reduction:" << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;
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
    return 0;
}
