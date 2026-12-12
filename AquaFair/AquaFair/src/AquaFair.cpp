#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include "WaterTank.h"
#include "WaterSupply.h"
#include "../WaterRequest.h"
#include "../RequestManager.h"
#include "../ResidentialArea.h"
#include "../ShortageAnalyzer.h"
#include "../WaterDistributor.h"
#include "../DistributionComparator.h"
#include <algorithm>
using namespace std;

int main()
{
    int choice;

    // Water Supply
    WaterSupply supply("Main Water Reservoir", 800, 1000);

    // Residential Areas
    vector<ResidentialArea> areas;
    vector<WaterRequest> requests;
    int nextRequestId = 1;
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

            ss >> id >> comma;
            getline(ss, name, ',');
            ss >> population >> comma;
            ss >> requiredWater >> comma;
            ss >> allocatedWater;

            areas.push_back(
                ResidentialArea(id, name, population,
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
        cout << "11. Manage Households" << endl;
        cout << "10. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
  
  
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
                ResidentialArea(id, name, population,
                    requiredWater, allocatedWater));

            ofstream file("areas.txt", ios::app);

            if (file.is_open())
            {
                file << id << "," << name << "," << population << ","
                    << requiredWater << "," << allocatedWater << endl;

                file.close();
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

            // Create a copy to preserve original area order
            vector<ResidentialArea> sortedAreas = areas;

            // Sort areas by ID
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
                waterBefore += area.getAllocatedWater();

            WaterDistributor::equalDistribution(
                areas, supply.getTotalAvailable());

            double waterAfter = 0;

            for (const ResidentialArea& area : areas)
                waterAfter += area.getAllocatedWater();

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
            // Save updated residential areas
            ofstream saveAreas("areas.txt");

            if (saveAreas.is_open())
            {
                for (const ResidentialArea& area : areas)
                {
                    saveAreas << area.getId() << ","
                        << area.getName() << ","
                        << area.getPopulation() << ","
                        << area.getRequiredWater() << ","
                        << area.getAllocatedWater() << endl;
                }

                saveAreas.close();
                cout << "\nArea Data Saved Successfully!" << endl;
            }
            else
            {
                cout << "\nUnable to save area data!" << endl;
            }
            break;
        }
        case 6:
        {
            cout << "\n--- Priority Water Distribution ---" << endl;

            double waterBefore = 0;

            for (const ResidentialArea& area : areas)
                waterBefore += area.getAllocatedWater();

            WaterDistributor::priorityDistribution(
                areas, supply.getTotalAvailable());

            double waterAfter = 0;

            for (const ResidentialArea& area : areas)
                waterAfter += area.getAllocatedWater();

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
            // Save updated residential areas
            ofstream saveAreas("areas.txt");

            if (saveAreas.is_open())
            {
                for (const ResidentialArea& area : areas)
                {
                    saveAreas << area.getId() << ","
                        << area.getName() << ","
                        << area.getPopulation() << ","
                        << area.getRequiredWater() << ","
                        << area.getAllocatedWater() << endl;
                }

                saveAreas.close();
                cout << "\nArea Data Saved Successfully!" << endl;
            }
            else
            {
                cout << "\nUnable to save area data!" << endl;
            }
            break;
        }
        case 7:
        {
            cout << "\n--- Distribution Comparison ---" << endl;

            // Create separate copies of residential areas
            vector<ResidentialArea> equalAreas = areas;
            vector<ResidentialArea> priorityAreas = areas;

            // Apply both methods using the same available water
            WaterDistributor::equalDistribution(
                equalAreas, supply.getTotalAvailable());

            WaterDistributor::priorityDistribution(
                priorityAreas, supply.getTotalAvailable());

            // Compare both distribution methods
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

            // Find selected area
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
                urgency
            );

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

                // Save updated residential areas
                ofstream saveAreas("areas.txt");

                if (saveAreas.is_open())
                {
                    for (const ResidentialArea& area : areas)
                    {
                        saveAreas << area.getId() << ","
                            << area.getName() << ","
                            << area.getPopulation() << ","
                            << area.getRequiredWater() << ","
                            << area.getAllocatedWater() << endl;
                    }

                    saveAreas.close();
                    cout << "Area Data Saved Successfully!" << endl;
                }
                else
                {
                    cout << "Unable to save area data!" << endl;
                }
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
            cout << "\nThank you for using AquaFair!" << endl;
            break;

        case 11:
        {
            int areaId, people, subChoice;
            double amount;

            cout << "\n--- Manage Households ---" << endl;
            cout << "1. Add Household" << endl;
            cout << "2. View Households" << endl;
            cout << "3. Allocate Water to Households" << endl;
            cout << "Enter choice: ";
            cin >> subChoice;

            cout << "\nEnter Area ID: ";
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
                cout << "Enter Number of People: ";
                cin >> people;

                if (people <= 0)
                {
                    cout << "Invalid number of people!" << endl;
                    break;
                }

                selectedArea->addHousehold(people);

                if (selectedArea->saveHouseholdsToFile("households.csv"))
                {
                    cout << "Household Added and Saved Successfully!" << endl;
                }
                else
                {
                    cout << "Unable to save household!" << endl;
                }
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

                cout << "Available Water: "
                    << supply.getTotalAvailable() << " litres" << endl;

                cout << "Enter Water Amount (litres): ";
                cin >> amount;

                if (amount <= 0)
                {
                    cout << "Invalid water amount!" << endl;
                    break;
                }

                if (amount > supply.getTotalAvailable())
                {
                    cout << "Not enough water available!" << endl;
                    break;
                }

                double distributed =
                    selectedArea->allocateWaterToHouseholds(amount);

                if (distributed > 0)
                {
                    supply.deductWater(distributed);

                    if (selectedArea->saveHouseholdsToFile("households.csv"))
                    {
                        cout << "Household allocation saved successfully!" << endl;
                        cout << "Water actually distributed: "
                            << distributed << " litres" << endl;
                        cout << "Remaining Water Supply: "
                            << supply.getTotalAvailable() << " litres" << endl;
                    }
                    else
                    {
                        cout << "Unable to save household allocation!" << endl;
                    }
                }
            }
            else
            {
                cout << "Invalid choice!" << endl;
            }

            break;
        }
                default:
                    cout << "\nInvalid choice! Please try again." << endl;
        }

    } while (choice != 10);

    return 0;
}