
#include "Entity.h"

Entity::Entity(int id, string name)
{
    this->id = id;
    this->name = name;
}

int Entity::getId() const
{
    return id;
}

string Entity::getName() const
{
    return name;
}
