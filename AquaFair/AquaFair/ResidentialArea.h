#pragma once
#include "Entity.h"
#include "Persistable.h"

class ResidentialArea : public Entity, public Persistable
{
private:
    int population;
    double requiredWater;
    double allocatedWater;

public:
    ResidentialArea(int id, string name, int population,
        double requiredWater, double allocatedWater);

    int getPopulation() const;
    double getRequiredWater() const;
    double getAllocatedWater() const;

    void setAllocatedWater(double amount);

    bool saveToFile(const string& filename) const override;
    bool loadFromFile(const string& filename) override;
};
