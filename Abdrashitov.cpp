#include "Participants.h"
#include <algorithm>

bool CompareItems(const pair<int, int>& a, const pair<int, int>& b)
{
    double ratioA = double(a.second) / a.first;
    double ratioB = double(b.second) / b.first;
    return ratioA > ratioB;
}

int greedy(vector<pair<int, int>>& items, int capacity)
{
    sort(items.begin(), items.end(), CompareItems);

    int totalValue = 0;
    int remainingCapacity = capacity;

    for (size_t i = 0; i < items.size(); i++)
    {
        if (items[i].first <= remainingCapacity)
        {
            remainingCapacity -= items[i].first;
            totalValue += items[i].second;
        }
    }

    return totalValue;
}

