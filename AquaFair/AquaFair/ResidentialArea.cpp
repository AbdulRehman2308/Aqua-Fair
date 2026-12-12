#include "ResidentialArea.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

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

void ResidentialArea::addHousehold(int people)
{
    int id = Household::getNextHouseholdID();

    string name = "Household " + to_string(id);
    double requirement = people * 50;

    Household household(id, name, people, requirement);

    households.push_back(household);
}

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

int ResidentialArea::getHouseholdCount() const
{
    return static_cast<int>(households.size());
}

// Save area to file
bool ResidentialArea::saveToFile(const string& filename) const
{
    ofstream file(filename, ios::app);

    if (!file.is_open())
    {
        return false;
    }

    file << id << "," << name << "," << population << ","
        << requiredWater << "," << allocatedWater << ","
        << urgency << endl;

    file.close();
    return true;
}

// Load area from file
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
        string fileUrgency = "Medium";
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

        // Read urgency if it exists
        if (ss >> comma && comma == ',')
        {
            getline(ss, fileUrgency);
        }

        if (fileId == id)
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