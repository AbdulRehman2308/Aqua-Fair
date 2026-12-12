
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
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

// Save all residential areas
void saveAreas(const vector<ResidentialArea>& areas)
{
    ofstream file("areas.txt");

    if (file.is_open())
    {
        for (const ResidentialArea& area : areas)
        {
            file << area.getId() << ","
                << area.getName() << ","
                << area.getPopulation() << ","
                << area.getRequiredWater() << ","
                << area.getAllocatedWater() << endl;
        }

        file.close();
        cout << "Area Data Saved Successfully!" << endl;
    }
    else
    {
        cout << "Unable to save area data!" << endl;
    }
}

// Demonstrate Household and additional OOP features
void displayHouseholdFeatures(vector<ResidentialArea>& areas)
{
    cout << "\n--- Household and OOP Features ---" << endl;

    if (areas.empty())
    {
        cout << "No residential area available!" << endl;
        return;
    }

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
    {
        cout << "\nHousehold records saved successfully!" << endl;
    }
    else
    {
        cout << "\nError saving household records!" << endl;
    }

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
    cout << "\n--- Area Household Records ---" << endl;

    for (const ResidentialArea& area : areas)
    {
        cout << "\nArea: " << area.getName() << endl;

        area.displayHouseholds();

        cout << "Total Households: "
            << area.getHouseholdCount() << endl;
    }
    // Simulation Test
    WaterSupply testSupply("Simulation Reservoir", 1000, 1000);

    double availableWater =
        Simulation::simulateSupplyReduction(testSupply, 20);

    cout << "\n--- Supply Simulation Test ---" << endl;
    cout << "Available Water After 20% Reduction: "
        << availableWater << " litres" << endl;

    // Static Counter Test
    cout << "\n--- Static Counter Test ---" << endl;

    cout << "Next Residential Area ID: "
        << Entity::getNextId() << endl;

    cout << "Next Household ID: "
        << Household::getNextHouseholdID() << endl;

    cout << "Total Simulation Runs: "
        << Simulation::getSimulationRuns() << endl;
}

// Main Function
int main()
{
    try
    {
        int choice;

        // Water Supply
        WaterSupply supply("Main Water Reservoir", 800, 1000);

        // Residential Areas and Emergency Requests
        vector<ResidentialArea> areas;
        vector<WaterRequest> requests;

        int nextRequestId = 1;

        // Load Emergency Requests
        ifstream requestFile("requests.txt");

        if (requestFile.is_open())
        {
            int id, areaId, urgencyValue, statusValue;
            double amount;
            string areaName, reason;
            char comma;

            while (requestFile >> id >> comma &&
                getline(requestFile, areaName, ',') &&
                requestFile >> areaId >> comma &&
                requestFile >> amount >> comma &&
                getline(requestFile, reason, ',') &&
                requestFile >> urgencyValue >> comma &&
                requestFile >> statusValue)
            {
                WaterRequest request(
                    id, areaId, areaName, amount, reason,
                    static_cast<UrgencyLevel>(urgencyValue));

                request.setStatus(
                    static_cast<RequestStatus>(statusValue));

                requests.push_back(request);

                if (id >= nextRequestId)
                {
                    nextRequestId = id + 1;
                }
            }

            requestFile.close();
        }

        // Load Residential Areas
        ifstream file("areas.txt");

        if (file.is_open())
        {
            string line;

            while (getline(file, line))
            {
                stringstream ss(line);

                int id, population;
                double requiredWater, allocatedWater;
                string name;
                char comma;

                if (!(ss >> id >> comma))
                    continue;

                if (!getline(ss, name, ','))
                    continue;

                if (!(ss >> population >> comma))
                    continue;

                if (!(ss >> requiredWater >> comma))
                    continue;

                if (!(ss >> allocatedWater))
                    continue;

                areas.push_back(
                    ResidentialArea(
                        id, name, population,
                        requiredWater, allocatedWater));
            }

            file.close();
        }

    if (areas.empty())
    {
        areas.push_back(ResidentialArea(1, "Area A", 1000, 700, 400));
        areas.push_back(ResidentialArea(2, "Area B", 1500, 900, 400));
        areas.push_back(ResidentialArea(3, "Area C", 800, 500, 400));
    }
    // Load saved household data
    for (ResidentialArea& area : areas)
    {
        area.loadHouseholdsFromFile("households.csv");
    }
   
    do
    {
        cout << "\n=================================" << endl;
        cout << "       AQUAFAIR WATER SYSTEM     " << endl;
        cout << "=================================" << endl;

        cout << "1. View Water Supply" << endl;
        cout << "2. Add Residential Area" << endl;
        cout << "3. View Residential Areas" << endl;
        cout << "4. Analyze Water Shortage" << endl;
        cout << "5. Equal Distribution" << endl;
        cout << "6. Priority Distribution" << endl;
        cout << "7. Compare Distribution" << endl;
        cout << "8. Emergency Water Request" << endl;
        cout << "9. View Emergency Requests" << endl;
        cout << "10. Household and OOP Features" << endl;
        cout << "11. Manage Households" << endl;
        cout << "12. Exit" << endl;

            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
            {
                cout << "\n--- Water Supply Details ---" << endl;

                cout << "Source Name: "
                    << supply.getSourceName() << endl;

                cout << "Available Water: "
                    << supply.getTotalAvailable() << " litres" << endl;

                cout << "Tank Capacity: "
                    << supply.getTank().getCapacity() << " litres" << endl;

                cout << "Current Tank Level: "
                    << supply.getTank().getCurrentLevel() << " litres" << endl;

                break;
            }

            case 2:
            {
                int id, population;
                string name;
                double requiredWater, allocatedWater;

                cout << "\n--- Add Residential Area ---" << endl;

                id = static_cast<int>(areas.size()) + 1;

                cout << "Enter Area Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Population: ";
                cin >> population;

                cout << "Enter Required Water (litres): ";
                cin >> requiredWater;

                cout << "Enter Already Allocated Water (litres): ";
                cin >> allocatedWater;

                if (population <= 0 || requiredWater <= 0 ||
                    allocatedWater < 0 || allocatedWater > requiredWater)
                {
                    cout << "Invalid area details!" << endl;
                    break;
                }

                areas.push_back(
                    ResidentialArea(
                        id, name, population,
                        requiredWater, allocatedWater));

                ofstream saveFile("areas.txt", ios::app);

                if (saveFile.is_open())
                {
                    saveFile << id << ","
                        << name << ","
                        << population << ","
                        << requiredWater << ","
                        << allocatedWater << endl;

                    saveFile.close();

                    cout << "\nResidential Area Added and Saved Successfully!" << endl;
                }
                else
                {
                    cout << "\nArea added, but file could not be opened!" << endl;
                }

                break;
            }

            case 3:
            {
                cout << "\n--- Residential Areas ---" << endl;

                if (areas.empty())
                {
                    cout << "No residential areas available!" << endl;
                    break;
                }

                vector<ResidentialArea> sortedAreas = areas;

                sort(sortedAreas.begin(), sortedAreas.end(),
                    [](const ResidentialArea& a, const ResidentialArea& b)
                    {
                        return a.getId() < b.getId();
                    });

                for (const ResidentialArea& area : sortedAreas)
                {
                    cout << "\nArea ID: " << area.getId() << endl;
                    cout << "Area Name: " << area.getName() << endl;
                    cout << "Population: " << area.getPopulation() << endl;

                    cout << "Required Water: "
                        << area.getRequiredWater() << " litres" << endl;

                    cout << "Allocated Water: "
                        << area.getAllocatedWater() << " litres" << endl;

                    cout << "------------------------" << endl;
                }

                break;
            }

            case 4:
            {
                cout << "\n--- Water Shortage Analysis ---" << endl;

                ShortageAnalyzer::rankAreas(areas);

                for (const ResidentialArea& area : areas)
                {
                    cout << "\nArea: " << area.getName() << endl;

                    cout << "Required Water: "
                        << area.getRequiredWater() << " litres" << endl;

                    cout << "Allocated Water: "
                        << area.getAllocatedWater() << " litres" << endl;

                    cout << "Shortage: "
                        << ShortageAnalyzer::calculateShortage(area)
                        << " litres" << endl;

                    cout << "------------------------" << endl;
                }

                break;
            }

            case 5:
            {
                cout << "\n--- Equal Water Distribution ---" << endl;

                double waterBefore = 0;

                for (const ResidentialArea& area : areas)
                {
                    waterBefore += area.getAllocatedWater();
                }

                WaterDistributor::equalDistribution(
                    areas, supply.getTotalAvailable());

                double waterAfter = 0;

                for (const ResidentialArea& area : areas)
                {
                    waterAfter += area.getAllocatedWater();
                }

                double distributedWater = waterAfter - waterBefore;

                supply.deductWater(distributedWater);

                for (const ResidentialArea& area : areas)
                {
                    cout << area.getName() << ": "
                        << area.getAllocatedWater() << " litres" << endl;
                }

                cout << "\nWater Distributed: "
                    << distributedWater << " litres" << endl;

                cout << "Remaining Water: "
                    << supply.getTotalAvailable() << " litres" << endl;

                saveAreas(areas);

                break;
            }

            case 6:
            {
                cout << "\n--- Priority Water Distribution ---" << endl;

                double waterBefore = 0;

                for (const ResidentialArea& area : areas)
                {
                    waterBefore += area.getAllocatedWater();
                }

                WaterDistributor::priorityDistribution(
                    areas, supply.getTotalAvailable());

                double waterAfter = 0;

                for (const ResidentialArea& area : areas)
                {
                    waterAfter += area.getAllocatedWater();
                }

                double distributedWater = waterAfter - waterBefore;

                supply.deductWater(distributedWater);

                for (const ResidentialArea& area : areas)
                {
                    cout << area.getName() << ": "
                        << area.getAllocatedWater() << " litres" << endl;
                }

                cout << "\nWater Distributed: "
                    << distributedWater << " litres" << endl;

                cout << "Remaining Water: "
                    << supply.getTotalAvailable() << " litres" << endl;

                saveAreas(areas);

                break;
            }

            case 7:
            {
                cout << "\n--- Distribution Comparison ---" << endl;

                vector<ResidentialArea> equalAreas = areas;
                vector<ResidentialArea> priorityAreas = areas;

                WaterDistributor::equalDistribution(
                    equalAreas, supply.getTotalAvailable());

                WaterDistributor::priorityDistribution(
                    priorityAreas, supply.getTotalAvailable());

                DistributionComparator::compareDistributions(
                    equalAreas, priorityAreas);

                break;
            }

            case 8:
            {
                int areaId, urgencyChoice;
                double amount;
                string reason;

                cout << "\n--- Emergency Water Request ---" << endl;

                cout << "Enter Area ID: ";
                cin >> areaId;

                ResidentialArea* selectedArea = nullptr;

                for (ResidentialArea& area : areas)
                {
                    if (area.getId() == areaId)
                    {
                        selectedArea = &area;
                        break;
                    }
                }

                if (selectedArea == nullptr)
                {
                    cout << "Area not found!" << endl;
                    break;
                }

                cout << "Enter Requested Water (litres): ";
                cin >> amount;

                cin.ignore();

                cout << "Enter Reason: ";
                getline(cin, reason);

                cout << "\nUrgency Level:" << endl;
                cout << "1. Low" << endl;
                cout << "2. Medium" << endl;
                cout << "3. High" << endl;
                cout << "4. Critical" << endl;
                cout << "Choose: ";
                cin >> urgencyChoice;

                if (urgencyChoice < 1 || urgencyChoice > 4)
                {
                    cout << "Invalid urgency choice!" << endl;
                    break;
                }

                UrgencyLevel urgency;

                if (urgencyChoice == 1)
                    urgency = UrgencyLevel::Low;
                else if (urgencyChoice == 2)
                    urgency = UrgencyLevel::Medium;
                else if (urgencyChoice == 3)
                    urgency = UrgencyLevel::High;
                else
                    urgency = UrgencyLevel::Critical;

                WaterRequest request(
                    nextRequestId++,
                    areaId,
                    selectedArea->getName(),
                    amount,
                    reason,
                    urgency);

                int approval;

                cout << "\nAdmin Approval (1 = Approve, 0 = Reject): ";
                cin >> approval;

                bool approved = (approval == 1);

                bool result = RequestManager::reviewRequest(
                    request, *selectedArea, supply, approved);

                requests.push_back(request);

                ofstream saveRequest("requests.txt", ios::app);

                if (saveRequest.is_open())
                {
                    saveRequest << request.getRequestId() << ","
                        << request.getAreaName() << ","
                        << request.getAreaId() << ","
                        << request.getRequestedAmount() << ","
                        << request.getReason() << ","
                        << static_cast<int>(request.getUrgency()) << ","
                        << static_cast<int>(request.getStatus()) << endl;

                    saveRequest.close();

                    cout << "Request Saved Successfully!" << endl;
                }
                else
                {
                    cout << "Unable to save request!" << endl;
                }

                if (result)
                {
                    cout << "\nRequest Approved Successfully!" << endl;
                    saveAreas(areas);
                }
                else
                {
                    cout << "\nRequest Rejected!" << endl;
                }

                break;
            }

            case 9:
            {
                cout << "\n--- Emergency Water Requests ---" << endl;

                if (requests.empty())
                {
                    cout << "No emergency requests found." << endl;
                }
                else
                {
                    for (const WaterRequest& request : requests)
                    {
                        cout << "\nRequest ID: "
                            << request.getRequestId() << endl;

                        cout << "Area Name: "
                            << request.getAreaName() << endl;

                        cout << "Requested Water: "
                            << request.getRequestedAmount() << " litres" << endl;

                        cout << "Reason: "
                            << request.getReason() << endl;

                        cout << "Urgency: ";

                        switch (request.getUrgency())
                        {
                        case UrgencyLevel::Low:
                            cout << "Low";
                            break;

                        case UrgencyLevel::Medium:
                            cout << "Medium";
                            break;

                        case UrgencyLevel::High:
                            cout << "High";
                            break;

                        case UrgencyLevel::Critical:
                            cout << "Critical";
                            break;
                        }

                        cout << "\nStatus: ";

                        switch (request.getStatus())
                        {
                        case RequestStatus::Pending:
                            cout << "Pending";
                            break;

                        case RequestStatus::Approved:
                            cout << "Approved";
                            break;

                        case RequestStatus::Rejected:
                            cout << "Rejected";
                            break;
                        }

                        cout << "\n------------------------" << endl;
                    }
                }

            break;
        }
        case 10:
            displayHouseholdFeatures(areas);
            break;
        case 11:
        {
            int subChoice;

            cout << "\n--- Manage Households ---" << endl;
            cout << "1. Add Household" << endl;
            cout << "2. View Households" << endl;
            cout << "3. Allocate Water to Households" << endl;
            cout << "Enter your choice: ";
            cin >> subChoice;

            int areaId;
            cout << "Enter Area ID: ";
            cin >> areaId;

            ResidentialArea* selectedArea = nullptr;

            for (ResidentialArea& area : areas)
            {
                if (area.getId() == areaId)
                {
                    selectedArea = &area;
                    break;
                }
            }

            if (selectedArea == nullptr)
            {
                cout << "Area not found!" << endl;
                break;
            }

            if (subChoice == 1)
            {
                int people;
                cout << "Enter number of people: ";
                cin >> people;

                if (people <= 0)
                {
                    cout << "Invalid number of people!" << endl;
                    break;
                }

                selectedArea->addHousehold(people);
                selectedArea->saveHouseholdsToFile("households.csv");

                cout << "Household added successfully!" << endl;
            }
            else if (subChoice == 2)
            {
                selectedArea->displayHouseholds();
            }
            else if (subChoice == 3)
            {
                if (selectedArea->getHouseholdCount() == 0)
                {
                    cout << "No households available!" << endl;
                    break;
                }

                cout << "Available water: "
                    << supply.getTotalAvailable() << " litres" << endl;

                double amount;
                cout << "Enter water amount: ";
                cin >> amount;

                if (amount <= 0 || amount > supply.getTotalAvailable())
                {
                    cout << "Invalid water amount!" << endl;
                    break;
                }

                double distributed =
                    selectedArea->allocateWaterToHouseholds(amount);

                supply.deductWater(distributed);

                selectedArea->saveHouseholdsToFile("households.csv");

                cout << "Water actually distributed: "
                    << distributed << " litres" << endl;

                cout << "Remaining Water Supply: "
                    << supply.getTotalAvailable() << " litres" << endl;
            }
            else
            {
                cout << "Invalid household option!" << endl;
            }

            break;
        }
        case 12:
            cout << "\nThank you for using AquaFair!" << endl;
            break;
        default:
            cout << "\nInvalid choice! Please try again." << endl;
        }

        } while (choice != 12);
    }
    catch (const exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}