#pragma once
#include "Entity.h"
#include "Persistable.h"
#include "Household.h"
#include <vector>
#include <string>

using namespace std;

class ResidentialArea : public Entity, public Persistable
{
private:
    int population;
    double requiredWater;
    double allocatedWater;
    string urgency;

    vector<Household> households;

public:
    ResidentialArea(int id, string name, int population,
        double requiredWater, double allocatedWater,
        string urgency = "Medium");

    int getPopulation() const;
    double getRequiredWater() const;
    double getAllocatedWater() const;
    string getUrgency() const;

    void setName(string newName);
    void setPopulation(int newPopulation);
    void setRequiredWater(double amount);
    void setAllocatedWater(double amount);
    void setUrgency(string newUrgency);

    void addHousehold(const Household& household);
    void addHousehold(int people);
    void displayHouseholds() const;
    double allocateWaterToHouseholds(double amount);
    int getHouseholdCount() const;
    bool saveHouseholdsToFile(const string& filename) const;
    bool loadHouseholdsFromFile(const string& filename);

    bool saveToFile(const string& filename) const override;
    bool loadFromFile(const string& filename) override;
};