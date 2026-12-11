
#pragma once

#include <vector>

template <typename T>
class Repository
{
private:
    std::vector<T> records;

public:
    void add(const T& record)
    {
        records.push_back(record);
    }

    int getCount() const
    {
        return static_cast<int>(records.size());
    }

    T* find(int index)
    {
        if (index < 0 || index >= records.size())
        {
            return nullptr;
        }

        return &records[index];
    }

    void displayCount() const
    {
        std::cout << "Total Records: " << records.size() << std::endl;
    }
};
