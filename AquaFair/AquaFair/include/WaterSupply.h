#pragma once
#include "WaterTank.h"
#include <string>

using namespace std;

class WaterSupply
{
private:
    string sourceName;
    double totalAvailable;
    WaterTank tank;

public:
    WaterSupply(string sourceName, double totalAvailable, double tankCapacity);

    string getSourceName() const;
    double getTotalAvailable() const;

    void reduceSupply(double percentage);
    void deductWater(double amount);

    WaterTank& getTank();
};