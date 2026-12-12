
#include "WaterSupply.h"

WaterSupply::WaterSupply(string sourceName, double totalAvailable, double tankCapacity)
    : sourceName(sourceName), totalAvailable(totalAvailable), tank(tankCapacity, totalAvailable)
{
}

string WaterSupply::getSourceName() const
{
    return sourceName;
}

double WaterSupply::getTotalAvailable() const
{
    return totalAvailable;
}
void WaterSupply::deductWater(double amount)
{
    if (amount > 0 && amount <= totalAvailable)
    {
        totalAvailable -= amount;
        tank.removeWater(amount);
    }
}

void WaterSupply::reduceSupply()
{
    reduceSupply(20);
}

void WaterSupply::reduceSupply(double percentage)
{
    if (percentage >= 0 && percentage <= 100)
    {
        totalAvailable = totalAvailable * (1 - percentage / 100);
        tank.removeWater(tank.getCurrentLevel() * percentage / 100);
    }
}

WaterTank& WaterSupply::getTank()
{
    return tank;
}
