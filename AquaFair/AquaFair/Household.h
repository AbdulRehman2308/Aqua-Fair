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

    static int nextHouseholdID;

    friend void compareHouseholds(
        const Household& h1,
        const Household& h2);

public:
    Household();
    Household(int id, string name, int people, double requirement);

    static int getNextHouseholdID();

    ~Household();

    void setWaterAllocated(double water);
    void allocateWater(double amount);
    int getHouseholdID() const;
    string getHouseholdName() const;
    int getNumberOfPeople() const;
    double getWaterRequirement() const;
    double getWaterAllocated() const;

    void displayHousehold() const;

    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
};
