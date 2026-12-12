#include "Household.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

int Household::nextHouseholdID = 1;

Household::Household()
{
    householdID = 0;
    householdName = "";
    numberOfPeople = 0;
    waterRequirement = 0;
    waterAllocated = 0;
}

Household::Household(int id, string name, int people, double requirement)
{
    householdID = id;
    householdName = name;
    numberOfPeople = people;
    waterRequirement = requirement;
    waterAllocated = 0;

    if (id >= nextHouseholdID)
    {
        nextHouseholdID = id + 1;
    }
}

int Household::getNextHouseholdID()
{
    return nextHouseholdID;
}

// Destructor
Household::~Household()
{}

void Household::setWaterAllocated(double water)
{
    if (water >= 0)
    {
        waterAllocated = water;
    }
}
void Household::allocateWater(double amount)
{
    if (amount > 0)
    {
        double remainingWater = waterRequirement - waterAllocated;

        if (amount > remainingWater)
        {
            amount = remainingWater;
        }

        waterAllocated += amount;
    }
}
int Household::getHouseholdID() const
{
    return householdID;
}

string Household::getHouseholdName() const
{
    return householdName;
}

int Household::getNumberOfPeople() const
{
    return numberOfPeople;
}

double Household::getWaterRequirement() const
{
    return waterRequirement;
}

double Household::getWaterAllocated() const
{
    return waterAllocated;
}

void Household::displayHousehold() const
{
    cout << "Household ID: " << householdID << endl;
    cout << "Household Name: " << householdName << endl;
    cout << "Number of People: " << numberOfPeople << endl;
    cout << "Water Requirement: " << waterRequirement << " litres" << endl;
    cout << "Water Allocated: " << waterAllocated << " litres" << endl;
}

bool Household::saveToFile(const string& filename) const
{
    vector<string> records;
    ifstream inputFile(filename);

    string line;
    bool found = false;

    if (inputFile.is_open())
    {
        while (getline(inputFile, line))
        {
            stringstream ss(line);
            int fileID;

            if (!(ss >> fileID))
            {
                records.push_back(line);
                continue;
            }

            if (fileID == householdID)
            {
                line = to_string(householdID) + "," +
                    householdName + "," +
                    to_string(numberOfPeople) + "," +
                    to_string(waterRequirement) + "," +
                    to_string(waterAllocated);

                found = true;
            }

            records.push_back(line);
        }

        inputFile.close();
    }

    if (!found)
    {
        records.push_back(
            to_string(householdID) + "," +
            householdName + "," +
            to_string(numberOfPeople) + "," +
            to_string(waterRequirement) + "," +
            to_string(waterAllocated)
        );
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

bool Household::loadFromFile(const string& filename)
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

        int fileID, filePeople;
        double fileRequirement, fileAllocated;
        string fileName;

        if (!(ss >> fileID))
            continue;

        if (ss.peek() != ',')
            continue;

        ss.ignore();

        if (!getline(ss, fileName, ','))
            continue;

        if (!(ss >> filePeople))
            continue;

        if (ss.peek() != ',')
            continue;

        ss.ignore();

        if (!(ss >> fileRequirement))
            continue;

        if (ss.peek() != ',')
            continue;

        ss.ignore();

        if (!(ss >> fileAllocated))
            continue;

        if (fileID == householdID)
        {
            householdName = fileName;
            numberOfPeople = filePeople;
            waterRequirement = fileRequirement;
            waterAllocated = fileAllocated;

            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Friend Function
void compareHouseholds(
    const Household& h1,
    const Household& h2)
{
    cout << "\n--- Household Comparison ---" << endl;

    if (h1.waterRequirement > h2.waterRequirement)
    {
        cout << h1.householdName
            << " requires more water." << endl;
    }
    else if (h2.waterRequirement > h1.waterRequirement)
    {
        cout << h2.householdName
            << " requires more water." << endl;
    }
    else
    {
        cout << "Both households have equal water requirements."
            << endl;
    }
}