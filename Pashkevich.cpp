
#include "Participants.h"

namespace {
    vector<int> currentItems;
    vector<int> bestItems;
    int bestValue;

    int search(const vector<pair<int, int>>& items,
        size_t index,
        int remainingCapacity,
        int currentValue) {

        if (index == items.size()) {
            if (currentValue > bestValue) {
                bestValue = currentValue;
                bestItems = currentItems;
            }
            return currentValue;
        }

        int best = search(items, index + 1,
            remainingCapacity, currentValue);

        int weight = items[index].first;
        int value = items[index].second;

        if (weight <= remainingCapacity) {
            currentItems.push_back(static_cast<int>(index));

            int withItem = search(
                items, index + 1,
                remainingCapacity - weight,
                currentValue + value
            );
            currentItems.pop_back();
            if (withItem > best) {
                best = withItem;
            }
        }

        return best;
    }

}

int bruteForce(vector<pair<int, int>>& items, int capacity, vector<int>& c) {
    c.clear();
    currentItems.clear();
    bestItems.clear();
    bestValue = 0;

    c.reserve(items.size());
    currentItems.reserve(items.size());
    bestItems.reserve(items.size());

    if (capacity < 0) return 0;

    vector<pair<int, int>> suitableItems;
    suitableItems.reserve(items.size());

    vector<int> indices;
    indices.reserve(items.size());

    for (int i = 0; i < items.size(); i++) {
        const auto& item = items[i];

        if (item.first < 0 || item.second < 0) {
            return 0;
        }

        if (item.first <= capacity) {
            suitableItems.push_back(item);
            indices.push_back(i);
        }
    }

    int result = search(suitableItems, 0, capacity, 0);

    for (int i : bestItems) {
        c.push_back(indices[i]);
    }
    return result;
}
