
#include "WaterTank.h"

WaterTank::WaterTank(double capacity, double currentLevel)
{
    this->capacity = capacity;

    if (currentLevel > capacity)
        this->currentLevel = capacity;
    else if (currentLevel < 0)
        this->currentLevel = 0;
    else
        this->currentLevel = currentLevel;
}

// Destructor
WaterTank::~WaterTank()
{
}

double WaterTank::getCapacity() const
{
    return capacity;
}

double WaterTank::getCurrentLevel() const
{
    return currentLevel;
}

void WaterTank::addWater(double amount)
{
    if (amount > 0)
    {
        currentLevel += amount;

        if (currentLevel > capacity)
            currentLevel = capacity;
    }
}

void WaterTank::removeWater(double amount)
{
    if (amount > 0)
    {
        currentLevel -= amount;

        if (currentLevel < 0)
            currentLevel = 0;
    }
}

WaterTank& WaterTank::operator+=(double amount)
{
    addWater(amount);
    return *this;
}
