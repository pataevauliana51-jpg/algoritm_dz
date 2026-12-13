
#include "Participants.h"

namespace {

    int search(const vector<pair<int, int>>& items,
        int index,
        int remainingCapacity,
        int currentValue) {

        if (index == static_cast<int>(items.size())) {
            return currentValue;
        }

        int best = search(items, index + 1,
            remainingCapacity, currentValue);

        int weight = items[index].first;
        int value = items[index].second;

        if (weight <= remainingCapacity) {
            int withItem = search(
                items, index + 1,
                remainingCapacity - weight,
                currentValue + value
            );

            if (withItem > best) {
                best = withItem;
            }
        }

        return best;
    }

}

int bruteForce(vector<pair<int, int>>& items, int capacity) {

    if (capacity < 0) return 0;

    vector<pair<int, int>> suitableItems;

    for (const auto& item : items) {
        if (item.first < 0 || item.second < 0) {
            return 0;
        }

        if (item.first <= capacity) {
            suitableItems.push_back(item);
        }
    }

    return search(suitableItems, 0, capacity, 0);
}
