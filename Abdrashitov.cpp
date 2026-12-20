#include "Participants.h"
#include <algorithm>

namespace
{
struct RankedItem
{
    int index;
    int weight;
    double ratio;
};

bool CompareItems(const RankedItem& a, const RankedItem& b)
{
    if (a.ratio != b.ratio)
        return a.ratio > b.ratio;
    if (a.weight != b.weight)
        return a.weight < b.weight;
    return a.index < b.index;
}
}

int greedy(vector<pair<int, int>>& items, int capacity, vector<int>& selected)
{
    selected.clear();
    if (capacity < 0)
        return 0;

    vector<RankedItem> rankedItems;
    rankedItems.reserve(items.size());
    int totalValue = 0;
    int remainingCapacity = capacity;

    for (size_t i = 0; i < items.size(); i++)
    {
        int weight = items[i].first;
        int value = items[i].second;

        if (weight < 0 || value <= 0)
            continue;

        int index = static_cast<int>(i);
        if (weight == 0)
        {
            selected.push_back(index);
            totalValue += value;
            continue;
        }

        rankedItems.push_back({index, weight, static_cast<double>(value) / weight});
    }

    sort(rankedItems.begin(), rankedItems.end(), CompareItems);

    for (const RankedItem& item : rankedItems)
    {
        if (remainingCapacity == 0)
            break;

        if (item.weight <= remainingCapacity)
        {
            remainingCapacity -= item.weight;
            totalValue += items[item.index].second;
            selected.push_back(item.index);
        }
    }

    return totalValue;
}
