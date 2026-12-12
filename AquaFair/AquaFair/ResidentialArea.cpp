
#include "ResidentialArea.h"
#include <fstream>
#include <sstream>
#include <iostream>

ResidentialArea::ResidentialArea(int id, string name, int population,
    double requiredWater, double allocatedWater)
    : Entity(id, name)
{
    this->population = population;
    this->requiredWater = requiredWater;
    this->allocatedWater = allocatedWater;
}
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

void ResidentialArea::setAllocatedWater(double amount)
{
    if (amount >= 0)
    {
        allocatedWater = amount;
    }
}

void ResidentialArea::addHousehold(const Household& household)
{
    households.push_back(household);
}

void ResidentialArea::displayHouseholds() const
{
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
