#pragma once
#include <string>
using namespace std;

class Persistable
{
public:
    virtual bool saveToFile(const string& filename) const = 0;

    virtual bool loadFromFile(const string& filename) = 0;

    virtual ~Persistable() = default;
};
