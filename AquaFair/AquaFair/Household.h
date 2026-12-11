
#pragma once
#include <string>
using namespace std;

class Household
{
private:
    int householdID;
    string householdName;
    int numberOfPeople;
    double waterRequirement;
    double waterAllocated;

public:
    Household();

    Household(int id, string name, int people, double requirement);

    void setWaterAllocated(double water);

    int getHouseholdID() const;
    string getHouseholdName() const;
    int getNumberOfPeople() const;
    double getWaterRequirement() const;
    double getWaterAllocated() const;

    void displayHousehold() const;

    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
};
