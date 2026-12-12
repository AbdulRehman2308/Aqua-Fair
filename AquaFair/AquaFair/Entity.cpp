#include "Entity.h"

int Entity::nextId = 1;

Entity::Entity(int id, string name)
{
    this->id = id;
    this->name = name;

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}

int Entity::getNextId()
{
    return nextId;
}

int Entity::getId() const
{
    return id;
}

string Entity::getName() const
{
    return name;
}