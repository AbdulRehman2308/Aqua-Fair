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
                << area.getAllocatedWater() << ","
                << area.getUrgency() << endl;
        }

        file.close();
        cout << "Area Data Saved Successfully!" << endl;
    }
    else
    {
        cout << "Unable to save area data!" << endl;
    }
}

// Save Water Supply
void saveWaterSupply(const WaterSupply& supply)
{
    ofstream file("supply.txt");

    if (file.is_open())
    {
        file << supply.getTotalAvailable();
        file.close();
    }
    else
    {
        cout << "Unable to save water supply!" << endl;
    }
}

// Load Water Supply
WaterSupply loadWaterSupply()
{
    ifstream file("supply.txt");

    double availableWater = 400;

    if (file.is_open())
    {
        double savedWater;

        if (file >> savedWater && savedWater >= 0)
        {
            availableWater = savedWater;
        }
        else
        {
            cout << "Invalid supply file. Using 400 litres." << endl;
        }

        file.close();
    }

    return WaterSupply(
        "Main Water Reservoir",
        availableWater,
        1000);
}

// Search Residential Area
void searchResidentialArea(const vector<ResidentialArea>& areas)
{
    int searchId;

    cout << "\n--- Search Residential Area ---" << endl;
    cout << "Enter Area ID: ";
    cin >> searchId;

    for (const ResidentialArea& area : areas)
    {
        if (area.getId() == searchId)
        {
            cout << "\nArea Found!" << endl;
            cout << "Area ID: " << area.getId() << endl;
            cout << "Area Name: " << area.getName() << endl;
            cout << "Population: " << area.getPopulation() << endl;
            cout << "Required Water: " << area.getRequiredWater() << " litres" << endl;
            cout << "Allocated Water: " << area.getAllocatedWater() << " litres" << endl;
            cout << "Urgency: " << area.getUrgency() << endl;
            return;
        }
    }

    cout << "\nResidential Area Not Found!" << endl;
}

// Edit Residential Area
void editResidentialArea(vector<ResidentialArea>& areas)
{
    int editId;

    cout << "\n--- Edit Residential Area ---" << endl;
    cout << "Enter Area ID: ";
    cin >> editId;

    for (ResidentialArea& area : areas)
    {
        if (area.getId() == editId)
        {
            string newName;
            string newUrgency;
            int newPopulation;
            int urgencyChoice;
            double newRequiredWater;
            double newAllocatedWater;

            cout << "\nCurrent Area Details:" << endl;
            cout << "Area Name: " << area.getName() << endl;
            cout << "Population: " << area.getPopulation() << endl;
            cout << "Required Water: " << area.getRequiredWater() << " litres" << endl;
            cout << "Allocated Water: " << area.getAllocatedWater() << " litres" << endl;
            cout << "Urgency: " << area.getUrgency() << endl;

            cin.ignore();

            cout << "\nEnter New Area Name: ";
            getline(cin, newName);

            cout << "Enter New Population: ";
            cin >> newPopulation;

            cout << "Enter New Required Water: ";
            cin >> newRequiredWater;

            cout << "Enter New Allocated Water: ";
            cin >> newAllocatedWater;

            cout << "\nSelect New Urgency:" << endl;
            cout << "1. Low" << endl;
            cout << "2. Medium" << endl;
            cout << "3. High" << endl;
            cout << "Choose: ";
            cin >> urgencyChoice;

            if (urgencyChoice == 1)
                newUrgency = "Low";
            else if (urgencyChoice == 2)
                newUrgency = "Medium";
            else if (urgencyChoice == 3)
                newUrgency = "High";
            else
            {
                cout << "\nInvalid urgency choice!" << endl;
                return;
            }

            if (newName.empty() || newPopulation <= 0 ||
                newRequiredWater <= 0 || newAllocatedWater < 0 ||
                newAllocatedWater > newRequiredWater)
            {
                cout << "\nInvalid Details! Area Not Updated." << endl;
                return;
            }

            area.setName(newName);
            area.setPopulation(newPopulation);
            area.setRequiredWater(newRequiredWater);
            area.setAllocatedWater(newAllocatedWater);
            area.setUrgency(newUrgency);

            cout << "\nResidential Area Updated Successfully!" << endl;
            saveAreas(areas);
            return;
        }
    }

    cout << "\nResidential Area Not Found!" << endl;
}

// Delete Residential Area
void deleteResidentialArea(vector<ResidentialArea>& areas)
{
    int deleteId;

    cout << "\n--- Delete Residential Area ---" << endl;
    cout << "Enter Area ID: ";
    cin >> deleteId;

    for (auto it = areas.begin(); it != areas.end(); ++it)
    {
        if (it->getId() == deleteId)
        {
            cout << "\nArea Found: " << it->getName() << endl;

            char confirm;
            cout << "Are you sure you want to delete it? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                areas.erase(it);
                cout << "\nResidential Area Deleted Successfully!" << endl;
                saveAreas(areas);
            }
            else
            {
                cout << "\nDeletion Cancelled!" << endl;
            }

            return;
        }
    }

    cout << "\nResidential Area Not Found!" << endl;
}

// Household and additional OOP features
void displayHouseholdFeatures(
    vector<ResidentialArea>& areas,
    const WaterSupply& supply)
{
    cout << "\n--- Household and OOP Features ---" << endl;

    if (areas.empty())
    {
        cout << "No residential area available!" << endl;
        return;
    }

    Household h1(101, "Household 101", 5, 150);
    Household h2(102, "Household 102", 4, 120);

    h1.setWaterAllocated(140);
    h2.setWaterAllocated(110);

    compareHouseholds(h1, h2);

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

    set<int> householdIDs;

    householdIDs.insert(h1.getHouseholdID());
    householdIDs.insert(h2.getHouseholdID());
    householdIDs.insert(h1.getHouseholdID());

    cout << "\n--- Household Set Test ---" << endl;
    cout << "Unique Household IDs: ";

    for (int id : householdIDs)
        cout << id << " ";

    cout << "\nTotal Unique Household IDs: "
        << householdIDs.size() << endl;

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

    cout << "\n--- Area Household Records ---" << endl;

    for (const ResidentialArea& area : areas)
    {
        cout << "\nArea: " << area.getName() << endl;

        area.displayHouseholds();

        cout << "Total Households: "
            << area.getHouseholdCount() << endl;
    }

    // Supply Simulation Test
    WaterSupply testSupply = supply;

    double availableWater =
        Simulation::simulateSupplyReduction(testSupply, 20);

    cout << "\n--- Supply Simulation Test ---" << endl;

    cout << "Original Available Water: "
        << supply.getTotalAvailable() << " litres" << endl;

    cout << "Reduction: 20%" << endl;

    cout << "Available Water After 20% Reduction: "
        << availableWater << " litres" << endl;

    cout << "Actual Reservoir Water: "
        << supply.getTotalAvailable() << " litres" << endl;

    cout << "\n--- Static Counter Test ---" << endl;

    cout << "Next Residential Area ID: "
        << Entity::getNextId() << endl;

    cout << "Next Household ID: "
        << Household::getNextHouseholdID() << endl;

    cout << "Total Simulation Runs: "
        << Simulation::getSimulationRuns() << endl;
}

// Water Supply Simulation
void runWaterSupplySimulation(WaterSupply& supply)
{
    int scenario;
    double reductionPercentage = 0;

    cout << "\n--- Water Supply Simulation ---" << endl;
    cout << "1. Normal Supply (0% Reduction)" << endl;
    cout << "2. Mild Shortage (20% Reduction)" << endl;
    cout << "3. Moderate Shortage (40% Reduction)" << endl;
    cout << "4. Severe Shortage (60% Reduction)" << endl;
    cout << "5. Critical Shortage (80% Reduction)" << endl;

    cout << "\nChoose Scenario: ";
    cin >> scenario;

    switch (scenario)
    {
    case 1: reductionPercentage = 0; break;
    case 2: reductionPercentage = 20; break;
    case 3: reductionPercentage = 40; break;
    case 4: reductionPercentage = 60; break;
    case 5: reductionPercentage = 80; break;

    default:
        cout << "Invalid scenario!" << endl;
        return;
    }

    WaterSupply simulatedSupply = supply;

    try
    {
        double remainingWater =
            Simulation::simulateSupplyReduction(
                simulatedSupply, reductionPercentage);

        cout << "\n--- Simulation Results ---" << endl;
        cout << "Original Available Water: "
            << supply.getTotalAvailable() << " litres" << endl;

        cout << "Water Reduction: "
            << reductionPercentage << "%" << endl;

        cout << "Remaining Simulated Water: "
            << remainingWater << " litres" << endl;

        cout << "Actual Reservoir Water: "
            << supply.getTotalAvailable() << " litres" << endl;

        cout << "Total Simulation Runs: "
            << Simulation::getSimulationRuns() << endl;

        cout << "\nSimulation Completed Successfully!" << endl;
    }
    catch (const exception& e)
    {
        cout << "\nSimulation Error: " << e.what() << endl;
    }
}
// Main Function
int main()
{
    try
    {
        int choice;

        // Load saved water supply
        WaterSupply supply = loadWaterSupply();

        // Create supply.txt if it does not exist
        saveWaterSupply(supply);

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
                    nextRequestId = id + 1;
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
                string urgency = "Medium";
                char comma;

                if (!(ss >> id >> comma) || comma != ',')
                    continue;

                if (!getline(ss, name, ','))
                    continue;

                if (!(ss >> population >> comma) || comma != ',')
                    continue;

                if (!(ss >> requiredWater >> comma) || comma != ',')
                    continue;

                if (!(ss >> allocatedWater))
                    continue;

                if (ss >> comma && comma == ',')
                    getline(ss, urgency);

                areas.push_back(
                    ResidentialArea(
                        id, name, population,
                        requiredWater, allocatedWater, urgency));
            }

            file.close();
        }

        // Default Areas
        if (areas.empty())
        {
            areas.push_back(
                ResidentialArea(1, "Area A", 1000, 700, 400, "Medium"));

            areas.push_back(
                ResidentialArea(2, "Area B", 1500, 900, 400, "Medium"));

            areas.push_back(
                ResidentialArea(3, "Area C", 800, 500, 400, "Medium"));
        }

        // Load saved household data
        for (ResidentialArea& area : areas)
        {
            area.loadHouseholdsFromFile("households.csv");
        }

        // Main Menu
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
            cout << "12. Search Residential Area" << endl;
            cout << "13. Edit Residential Area" << endl;
            cout << "14. Delete Residential Area" << endl;
            cout << "15. Water Supply Simulation" << endl;
            cout << "16. Exit" << endl;

            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
            {
                cout << "\n--- Water Supply Details ---" << endl;
                cout << "Source Name: " << supply.getSourceName() << endl;
                cout << "Available Water: " << supply.getTotalAvailable() << " litres" << endl;
                cout << "Tank Capacity: " << supply.getTank().getCapacity() << " litres" << endl;
                cout << "Current Tank Level: " << supply.getTank().getCurrentLevel() << " litres" << endl;
                break;
            }

            case 2:
            {
                int id = 1;
                int population;
                int urgencyChoice;

                string name;
                string urgency;

                double requiredWater;
                double allocatedWater;

                cout << "\n--- Add Residential Area ---" << endl;

                for (const ResidentialArea& area : areas)
                {
                    if (area.getId() >= id)
                        id = area.getId() + 1;
                }

                cin.ignore();

                cout << "Enter Area Name: ";
                getline(cin, name);

                cout << "Enter Population: ";
                cin >> population;

                cout << "Enter Required Water (litres): ";
                cin >> requiredWater;

                cout << "Enter Already Allocated Water (litres): ";
                cin >> allocatedWater;

                cout << "\nSelect Urgency Level:" << endl;
                cout << "1. Low" << endl;
                cout << "2. Medium" << endl;
                cout << "3. High" << endl;
                cout << "Choose: ";
                cin >> urgencyChoice;

                if (urgencyChoice == 1)
                    urgency = "Low";
                else if (urgencyChoice == 2)
                    urgency = "Medium";
                else if (urgencyChoice == 3)
                    urgency = "High";
                else
                {
                    cout << "Invalid urgency choice!" << endl;
                    break;
                }

                if (name.empty() || population <= 0 ||
                    requiredWater <= 0 || allocatedWater < 0 ||
                    allocatedWater > requiredWater)
                {
                    cout << "Invalid area details!" << endl;
                    break;
                }

                areas.push_back(
                    ResidentialArea(
                        id, name, population,
                        requiredWater, allocatedWater, urgency));

                saveAreas(areas);

                cout << "\nResidential Area Added Successfully!" << endl;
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
                    cout << "Required Water: " << area.getRequiredWater() << " litres" << endl;
                    cout << "Allocated Water: " << area.getAllocatedWater() << " litres" << endl;
                    cout << "Urgency: " << area.getUrgency() << endl;
                    cout << "------------------------" << endl;
                }

                break;
            }

            case 4:
            {
                cout << "\n--- Water Shortage Analysis ---" << endl;

                if (areas.empty())
                {
                    cout << "No residential areas available!" << endl;
                    break;
                }

                vector<ResidentialArea> rankedAreas = areas;
                ShortageAnalyzer::rankAreas(rankedAreas);

                for (const ResidentialArea& area : rankedAreas)
                {
                    cout << "\nArea: " << area.getName() << endl;
                    cout << "Population: " << area.getPopulation() << endl;
                    cout << "Urgency: " << area.getUrgency() << endl;
                    cout << "Required Water: " << area.getRequiredWater() << " litres" << endl;
                    cout << "Allocated Water: " << area.getAllocatedWater() << " litres" << endl;

                    cout << "Shortage: "
                        << ShortageAnalyzer::calculateShortage(area) << " litres" << endl;

                    cout << "Coverage Percentage: "
                        << ShortageAnalyzer::calculateCoveragePercentage(area) << "%" << endl;

                    cout << "Shortage Percentage: "
                        << ShortageAnalyzer::calculateShortagePercentage(area) << "%" << endl;

                    cout << "Severity Level: "
                        << ShortageAnalyzer::getSeverityLevel(area) << endl;

                    cout << "------------------------" << endl;
                }

                break;
            }

            // Equal Distribution - Simulation Only
            case 5:
            {
                cout << "\n--- Equal Water Distribution ---" << endl;

                vector<ResidentialArea> equalAreas = areas;

                double waterBefore = 0;

                for (const ResidentialArea& area : equalAreas)
                    waterBefore += area.getAllocatedWater();

                WaterDistributor::equalDistribution(
                    equalAreas, supply.getTotalAvailable());

                double waterAfter = 0;

                for (const ResidentialArea& area : equalAreas)
                    waterAfter += area.getAllocatedWater();

                double distributedWater = waterAfter - waterBefore;

                for (const ResidentialArea& area : equalAreas)
                {
                    cout << area.getName() << ": "
                        << area.getAllocatedWater() << " litres" << endl;
                }

                cout << "\nWater Distributed: " << distributedWater << " litres" << endl;
                cout << "Remaining Simulation Water: "
                    << supply.getTotalAvailable() - distributedWater << " litres" << endl;

                cout << "\nOriginal area data and reservoir unchanged." << endl;
                break;
            }

            // Priority Distribution - Simulation Only
            case 6:
            {
                cout << "\n--- Priority Water Distribution ---" << endl;

                vector<ResidentialArea> priorityAreas = areas;

                double waterBefore = 0;

                for (const ResidentialArea& area : priorityAreas)
                    waterBefore += area.getAllocatedWater();

                WaterDistributor::priorityDistribution(
                    priorityAreas, supply.getTotalAvailable());

                double waterAfter = 0;

                for (const ResidentialArea& area : priorityAreas)
                    waterAfter += area.getAllocatedWater();

                double distributedWater = waterAfter - waterBefore;

                for (const ResidentialArea& area : priorityAreas)
                {
                    cout << area.getName() << ": "
                        << area.getAllocatedWater() << " litres" << endl;
                }

                cout << "\nWater Distributed: " << distributedWater << " litres" << endl;
                cout << "Remaining Simulation Water: "
                    << supply.getTotalAvailable() - distributedWater << " litres" << endl;

                cout << "\nOriginal area data and reservoir unchanged." << endl;
                break;
            }

            // Compare Distribution - Simulation Only
            case 7:
            {
                if (areas.empty())
                {
                    cout << "\nNo residential areas available!" << endl;
                    break;
                }

                vector<ResidentialArea> equalAreas = areas;
                vector<ResidentialArea> priorityAreas = areas;

                double comparisonWater = supply.getTotalAvailable();

                WaterDistributor::equalDistribution(
                    equalAreas, comparisonWater);

                WaterDistributor::priorityDistribution(
                    priorityAreas, comparisonWater);

                DistributionComparator::compareDistributions(
                    equalAreas, priorityAreas);

                break;
            }
            // Emergency Water Request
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

                if (amount <= 0)
                {
                    cout << "Invalid requested amount!" << endl;
                    break;
                }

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

                bool result = RequestManager::reviewRequest(
                    request, *selectedArea, supply, approval == 1);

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
                    saveWaterSupply(supply);
                }
                else
                {
                    cout << "\nRequest Rejected!" << endl;
                }

                break;
            }

            // View Emergency Requests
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
                        cout << "\nRequest ID: " << request.getRequestId() << endl;
                        cout << "Area Name: " << request.getAreaName() << endl;
                        cout << "Requested Water: " << request.getRequestedAmount() << " litres" << endl;
                        cout << "Reason: " << request.getReason() << endl;

                        cout << "Urgency: ";

                        switch (request.getUrgency())
                        {
                        case UrgencyLevel::Low: cout << "Low"; break;
                        case UrgencyLevel::Medium: cout << "Medium"; break;
                        case UrgencyLevel::High: cout << "High"; break;
                        case UrgencyLevel::Critical: cout << "Critical"; break;
                        }

                        cout << "\nStatus: ";

                        switch (request.getStatus())
                        {
                        case RequestStatus::Pending: cout << "Pending"; break;
                        case RequestStatus::Approved: cout << "Approved"; break;
                        case RequestStatus::Rejected: cout << "Rejected"; break;
                        }

                        cout << "\n------------------------" << endl;
                    }
                }

                break;
            }

            // Household and OOP Features
            case 10:
            {
                displayHouseholdFeatures(areas, supply);
                break;
            }

            // Manage Households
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

                    if (amount <= 0 ||
                        amount > supply.getTotalAvailable())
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

            // Search Residential Area
            case 12:
            {
                searchResidentialArea(areas);
                break;
            }

            // Edit Residential Area
            case 13:
            {
                editResidentialArea(areas);
                break;
            }

            // Delete Residential Area
            case 14:
            {
                deleteResidentialArea(areas);
                break;
            }

            // Water Supply Simulation
            case 15:
            {
                runWaterSupplySimulation(supply);
                break;
            }

            // Exit
            case 16:
            {
                cout << "\nThank you for using AquaFair!" << endl;
                break;
            }

            default:
            {
                cout << "\nInvalid choice! Please try again." << endl;
                break;
            }
            }

            // Save the actual reservoir balance after every menu operation
            saveWaterSupply(supply);

        } while (choice != 16);
    }
    catch (const exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}