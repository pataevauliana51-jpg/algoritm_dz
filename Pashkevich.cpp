
#include "Participants.h"

namespace {

    int search(const vector<pair<int, int>>& items,
        int index,
        int capacity,
        int currentWeight,
        int currentValue) {

        // Если все предметы рассмотрены
        if (index == static_cast<int>(items.size())) {
            return currentValue;
        }

        // Вариант 1: не берем предмет
        int withoutItem = search(items, index + 1, capacity,
            currentWeight, currentValue);

        // Текущий предмет
        int weight = items[index].first;
        int value = items[index].second;

        // Вариант 2: берем предмет, если он помещается
        if (weight <= capacity - currentWeight) {

            int withItem = search(
                items, index + 1, capacity,
                currentWeight + weight,
                currentValue + value
            );

            if (withItem > withoutItem) {
                withoutItem = withItem;
            }
        }

        return withoutItem;
    }

}

int bruteForce(vector<pair<int, int>>& items,
    int capacity) {

    if (capacity < 0) return 0;

    for (const auto& item : items) {
        if (item.first < 0 || item.second < 0) {
            return 0;
        }
    }

    return search(items, 0, capacity, 0, 0);
}
