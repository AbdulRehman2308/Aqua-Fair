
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

    // Friend Function
    friend void compareHouseholds(
        const Household& h1,
        const Household& h2);

public:
    Household();

    Household(int id, string name, int people, double requirement);

    // Destructor
    ~Household();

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
