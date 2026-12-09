
#pragma once
#include <string>
using namespace std;

class Entity
{
protected:
    int id;
    string name;

public:
    Entity(int id, string name);

    int getId() const;
    string getName() const;

    virtual ~Entity() = default;
};
