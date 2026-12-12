#pragma once
#include <string>
using namespace std;

class Entity
{
protected:
    int id;
    string name;

private:
    static int nextId;

public:
    Entity(int id, string name);

    static int getNextId();

    int getId() const;
    string getName() const;

    virtual ~Entity() = default;
};