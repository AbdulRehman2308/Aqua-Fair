
#pragma once

class AllocationStrategy
{
public:
    virtual void allocate() = 0;

    virtual ~AllocationStrategy()
    {
    }
};
