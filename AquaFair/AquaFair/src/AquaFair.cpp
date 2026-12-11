
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <exception>

#include "WaterTank.h"
#include "WaterSupply.h"
#include "../Entity.h"
#include "../WaterRequest.h"
#include "../RequestManager.h"
#include "../ResidentialArea.h"
#include "../ShortageAnalyzer.h"
#include "../DistributionComparator.h"
#include "../Household.h"
#include "../AllocationEngine.h"
#include "../EqualAllocationStrategy.h"
#include "../PriorityAllocationStrategy.h"
#include "../Simulation.h"
#include "../Repository.h"

using namespace std;

int main()
{
    try
    {
        // Water Supply
        WaterSupply supply("Main Water Reservoir", 800, 1000);

        cout << "Water Source: " << supply.getSourceName() << endl;
        cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;
        cout << "Tank Capacity: " << supply.getTank().getCapacity() << " litres" << endl;
        cout << "Tank Water Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;

        // Water Supply Simulation
        double availableWater =
            Simulation::simulateSupplyReduction(supply, 20);

        cout << "\nAfter 20% Supply Reduction:" << endl;
        cout << "Available Water: " << availableWater << " litres" << endl;

        // Function Overloading Test
        WaterSupply testSupply("Test Reservoir", 1000, 1000);

        testSupply.reduceSupply();

        cout << "\n--- Function Overloading Test ---" << endl;
        cout << "Default 20% Reduction: "
            << testSupply.getTotalAvailable() << " litres" << endl;

        testSupply.reduceSupply(30);

        cout << "After Additional 30% Reduction: "
            << testSupply.getTotalAvailable() << " litres" << endl;

        // Emergency Water Request
        ResidentialArea area(1, "Area A", 1000, 700, 400);

        WaterRequest request(
            1, 1, "Area A", 200,
            "Emergency water shortage",
            UrgencyLevel::High
        );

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

        // Create Residential Areas
        vector<ResidentialArea> areas;

        areas.push_back(ResidentialArea(1, "Area A", 1000, 700, 400));
        areas.push_back(ResidentialArea(2, "Area B", 1500, 900, 400));
        areas.push_back(ResidentialArea(3, "Area C", 800, 500, 400));

        // Create Households
        Household h1(101, "Household 101", 5, 150);
        Household h2(102, "Household 102", 4, 120);

        h1.setWaterAllocated(140);
        h2.setWaterAllocated(110);

        // Friend Function Test
        compareHouseholds(h1, h2);

        // STL Map Test
        map<int, Household> householdMap;

        householdMap.insert({ h1.getHouseholdID(), h1 });
        householdMap.insert({ h2.getHouseholdID(), h2 });

        cout << "\n--- Household Map Search ---" << endl;

        auto mapResult = householdMap.find(101);

        if (mapResult != householdMap.end())
        {
            cout << "Household found using ID 101:" << endl;
            mapResult->second.displayHousehold();
        }
        else
        {
            cout << "Household not found!" << endl;
        }

        // STL Set Test
        set<int> householdIDs;

        householdIDs.insert(h1.getHouseholdID());
        householdIDs.insert(h2.getHouseholdID());

        householdIDs.insert(h1.getHouseholdID());

        cout << "\n--- Household Set Test ---" << endl;
        cout << "Unique Household IDs: ";

        for (int id : householdIDs)
        {
            cout << id << " ";
        }

        cout << "\nTotal Unique Household IDs: "
            << householdIDs.size() << endl;

        // Add Households to Area A
        areas[0].addHousehold(h1);
        areas[0].addHousehold(h2);

        // Repository Template
        Repository<Household> householdRepository;

        householdRepository.add(h1);
        householdRepository.add(h2);

        cout << "\n--- Household Repository ---" << endl;

        householdRepository.displayCount();

        Household* foundHousehold = householdRepository.find(0);

        if (foundHousehold != nullptr)
        {
            cout << "\nHousehold Found in Repository:" << endl;
            foundHousehold->displayHousehold();
        }

        // Save Household Records
        bool saved1 = h1.saveToFile("data/households.csv");
        bool saved2 = h2.saveToFile("data/households.csv");

        if (saved1 && saved2)
            cout << "\nHousehold records saved successfully!" << endl;
        else
            cout << "\nError saving household records!" << endl;

        // Load Household From CSV
        Household loadedHousehold(101, "", 0, 0);

        if (loadedHousehold.loadFromFile("data/households.csv"))
        {
            cout << "\n--- Loaded Household From CSV ---" << endl;
            loadedHousehold.displayHousehold();
        }
        else
        {
            cout << "\nError loading household!" << endl;
        }

        // Display Household Information
        cout << "\n--- Area A Household Records ---" << endl;

        areas[0].displayHouseholds();

        cout << "Total Households: "
            << areas[0].getHouseholdCount() << endl;

        // Shortage Ranking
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

        // Separate Copies for Both Distribution Methods
        vector<ResidentialArea> equalAreas = areas;
        vector<ResidentialArea> priorityAreas = areas;

        // Create Allocation Strategies
        EqualAllocationStrategy equalStrategy;
        PriorityAllocationStrategy priorityStrategy;

        // Equal Allocation
        AllocationEngine equalEngine(&equalStrategy);

        equalEngine.executeAllocation(equalAreas, availableWater);

        cout << "\n--- Equal Distribution ---" << endl;

        for (const ResidentialArea& residentialArea : equalAreas)
        {
            cout << residentialArea.getName() << ": "
                << residentialArea.getAllocatedWater() << " litres" << endl;
        }

        // Priority Allocation
        AllocationEngine priorityEngine(&priorityStrategy);

        priorityEngine.executeAllocation(priorityAreas, availableWater);

        cout << "\n--- Priority Distribution ---" << endl;

        for (const ResidentialArea& residentialArea : priorityAreas)
        {
            cout << residentialArea.getName() << ": "
                << residentialArea.getAllocatedWater() << " litres" << endl;
        }

        // Compare Both Distribution Methods
        DistributionComparator::compareDistributions(
            equalAreas, priorityAreas
        );

        // Static Counter Test
        cout << "\n--- Static Counter Test ---" << endl;

        cout << "Next Residential Area ID: "
            << Entity::getNextId() << endl;

        cout << "Next Household ID: "
            << Household::getNextHouseholdID() << endl;

        cout << "Total Simulation Runs: "
            << Simulation::getSimulationRuns() << endl;
    }
    catch (const exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
