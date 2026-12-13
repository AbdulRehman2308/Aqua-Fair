#include "ResidentialArea.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

ResidentialArea::ResidentialArea(int id, string name, int population,
    double requiredWater, double allocatedWater, string urgency)
    : Entity(id, name)
{
    this->population = population;
    this->requiredWater = requiredWater;
    this->allocatedWater = allocatedWater;
    setUrgency(urgency);
}
// Getters
int ResidentialArea::getPopulation() const
{
    return population;
}

double ResidentialArea::getRequiredWater() const
{
    return requiredWater;
}

double ResidentialArea::getAllocatedWater() const
{
    return allocatedWater;
}

string ResidentialArea::getUrgency() const
{
    return urgency;
}

// Setters
void ResidentialArea::setName(string newName)
{
    if (!newName.empty())
    {
        name = newName;
    }
}

void ResidentialArea::setPopulation(int newPopulation)
{
    if (newPopulation >= 0)
    {
        population = newPopulation;
    }
}

void ResidentialArea::setRequiredWater(double amount)
{
    if (amount >= 0)
    {
        requiredWater = amount;
    }
}

void ResidentialArea::setAllocatedWater(double amount)
{
    if (amount >= 0)
    {
        allocatedWater = amount;
    }
}

void ResidentialArea::setUrgency(string newUrgency)
{
    if (newUrgency == "Low" ||
        newUrgency == "Medium" ||
        newUrgency == "High")
    {
        urgency = newUrgency;
    }
    else
    {
        urgency = "Medium";
    }
}

// Household functions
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

// Save Residential Area
bool ResidentialArea::saveToFile(const string& filename) const
{
    ofstream file(filename, ios::app);

    if (!file.is_open())
        return false;

    file << id << "," << name << "," << population << ","
        << requiredWater << "," << allocatedWater << ","
        << urgency << endl;

    file.close();
    return true;
}

// Load Residential Area
bool ResidentialArea::loadFromFile(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
        return false;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        int fileID, filePopulation;
        double fileRequired, fileAllocated;
        string fileName;
        string fileUrgency = "Medium";
        char comma;

        if (!(ss >> fileID >> comma) || comma != ',')
            continue;

        if (!getline(ss, fileName, ','))
            continue;

        if (!(ss >> filePopulation >> comma) || comma != ',')
            continue;

        if (!(ss >> fileRequired >> comma) || comma != ',')
            continue;

        if (!(ss >> fileAllocated))
            continue;

        if (ss >> comma && comma == ',')
            getline(ss, fileUrgency);

        if (fileID == id)
        {
            name = fileName;
            population = filePopulation;
            requiredWater = fileRequired;
            allocatedWater = fileAllocated;
            setUrgency(fileUrgency);

            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Save Households to CSV
bool ResidentialArea::saveHouseholdsToFile(const string& filename) const
{
    vector<string> records;
    ifstream inputFile(filename);

    string line;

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
            records.push_back(line);
    }

    inputFile.close();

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
        return false;

    for (const string& record : records)
        outputFile << record << endl;

    outputFile.close();
    return true;
}

// Load Households from CSV
bool ResidentialArea::loadHouseholdsFromFile(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
        return false;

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
