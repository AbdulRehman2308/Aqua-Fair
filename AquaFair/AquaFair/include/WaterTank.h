
#pragma once
using namespace std;

class WaterTank
{
private:
    double capacity;
    double currentLevel;

public:
    WaterTank(double capacity = 0, double currentLevel = 0);

    ~WaterTank();

    double getCapacity() const;
    double getCurrentLevel() const;

    void addWater(double amount);
    void removeWater(double amount);

    WaterTank& operator+=(double amount);
};
