
#include "ResidentialArea.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

// Constructor
ResidentialArea::ResidentialArea(int id, string name, int population,
    double requiredWater, double allocatedWater)
    : Entity(id, name)
{
    this->population = population;
    this->requiredWater = requiredWater;
    this->allocatedWater = allocatedWater;
}

// Add Household using existing Household object
void ResidentialArea::addHousehold(const Household& household)
{
    households.push_back(household);
}

// Add Household using number of people
void ResidentialArea::addHousehold(int people)
{
    int id = Household::getNextHouseholdID();

    string name = "Household " + to_string(id);

    double requirement = people * 50;

    Household household(id, name, people, requirement);

    households.push_back(household);
}

// Display all households
void ResidentialArea::displayHouseholds() const
{
    if (households.empty())
    {
        cout << "No households available!" << endl;
        return;
    }

    for (const Household& household : households)
    {
        household.displayHousehold();
        cout << "----------------------" << endl;
    }
}

// Allocate water to households
double ResidentialArea::allocateWaterToHouseholds(double amount)
{
    if (amount <= 0)
    {
        cout << "Invalid water amount!" << endl;
        return 0;
    }

    if (households.empty())
    {
        cout << "No households available!" << endl;
        return 0;
    }

    double remainingWater = amount;
    double allocatedAmount = 0;

    for (Household& household : households)
    {
        double shortage =
            household.getWaterRequirement() -
            household.getWaterAllocated();

        if (shortage > 0 && remainingWater > 0)
        {
            double allocation = min(shortage, remainingWater);

            household.allocateWater(allocation);

            remainingWater -= allocation;
            allocatedAmount += allocation;
        }
    }

    cout << "Water allocated to households successfully!" << endl;

    return allocatedAmount;
}

// Get household count
int ResidentialArea::getHouseholdCount() const
{
    return static_cast<int>(households.size());
}

// Get population
int ResidentialArea::getPopulation() const
{
    return population;
}

// Get required water
double ResidentialArea::getRequiredWater() const
{
    return requiredWater;
}

// Get allocated water
double ResidentialArea::getAllocatedWater() const
{
    return allocatedWater;
}

// Set allocated water
void ResidentialArea::setAllocatedWater(double amount)
{
    if (amount >= 0)
    {
        allocatedWater = amount;
    }
}

// Save residential area to file
bool ResidentialArea::saveToFile(const string& filename) const
{
    ofstream file(filename, ios::app);

    if (!file.is_open())
    {
        return false;
    }

    file << id << "," << name << "," << population << ","
        << requiredWater << "," << allocatedWater << endl;

    file.close();
    return true;
}

// Load residential area from file
bool ResidentialArea::loadFromFile(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        int fileId, filePopulation;
        double fileRequired, fileAllocated;
        string fileName;
        char comma;

        if (!(ss >> fileId >> comma) || comma != ',')
            continue;

        if (!getline(ss, fileName, ','))
            continue;

        if (!(ss >> filePopulation >> comma) || comma != ',')
            continue;

        if (!(ss >> fileRequired >> comma) || comma != ',')
            continue;

        if (!(ss >> fileAllocated))
            continue;

        if (fileId == id)
        {
            name = fileName;
            population = filePopulation;
            requiredWater = fileRequired;
            allocatedWater = fileAllocated;

            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Save households to CSV file
bool ResidentialArea::saveHouseholdsToFile(const string& filename) const
{
    vector<string> records;
    ifstream inputFile(filename);

    string line;

    // Keep records belonging to other areas
    while (getline(inputFile, line))
    {
        stringstream ss(line);
        int fileAreaID;
        char comma;

        if (!(ss >> fileAreaID >> comma) || comma != ',')
        {
            records.push_back(line);
            continue;
        }

        if (fileAreaID != id)
        {
            records.push_back(line);
        }
    }

    inputFile.close();

    // Add current area's households
    for (const Household& household : households)
    {
        string record =
            to_string(id) + "," +
            to_string(household.getHouseholdID()) + "," +
            household.getHouseholdName() + "," +
            to_string(household.getNumberOfPeople()) + "," +
            to_string(household.getWaterRequirement()) + "," +
            to_string(household.getWaterAllocated());

        records.push_back(record);
    }

    ofstream outputFile(filename);

    if (!outputFile.is_open())
    {
        return false;
    }

    for (const string& record : records)
    {
        outputFile << record << endl;
    }

    outputFile.close();
    return true;
}

// Load households from CSV file
bool ResidentialArea::loadHouseholdsFromFile(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    households.clear();

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        int fileAreaID, householdID, people;
        double requirement, allocated;
        string householdName;
        char comma;

        if (!(ss >> fileAreaID >> comma) || comma != ',')
            continue;

        if (!(ss >> householdID >> comma) || comma != ',')
            continue;

        if (!getline(ss, householdName, ','))
            continue;

        if (!(ss >> people >> comma) || comma != ',')
            continue;

        if (!(ss >> requirement >> comma) || comma != ',')
            continue;

        if (!(ss >> allocated))
            continue;

        if (fileAreaID == id)
        {
            Household household(
                householdID, householdName, people, requirement);

            household.setWaterAllocated(allocated);
            households.push_back(household);
        }
    }

    file.close();
    return true;
}
