
#include <iostream>
#include "WaterTank.h"
#include "WaterSupply.h"

using namespace std;

int main()
{
    WaterSupply supply("Main Water Reservoir", 800, 1000);

    cout << "Water Source: " << supply.getSourceName() << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;

    cout << "Tank Capacity: " << supply.getTank().getCapacity() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;

    supply.reduceSupply(20);

    cout << "\nAfter 20% Supply Reduction:" << endl;
    cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;
    cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;

    return 0;
}
