#include "Participants.h"
#include <map>
#include <algorithm>

static int solve(const vector<pair<int, int>>& items,
    int i, int capacity,
    vector<map<int, int>>& memo) {

    if (i == items.size())
        return 0;

    if (memo[i].count(capacity))
        return memo[i][capacity];

    int weight = items[i].first;
    int value = items[i].second;

    // Не берем предмет
    int best = solve(items, i + 1, capacity, memo);

    // Берем предмет, если он помещается
    if (weight <= capacity)
        best = max(best, value +
            solve(items, i + 1, capacity - weight, memo));

    // Запоминаем результат
    memo[i][capacity] = best;

    return best;
}

int topDown(vector<pair<int, int>>& items, int capacity,
    vector<int>& c) {

    vector<map<int, int>> memo(items.size());

    int best = solve(items, 0, capacity, memo);

    c.clear();

    // Восстанавливаем выбранные предметы
    for (int i = 0; i < items.size(); i++) {

        int weight = items[i].first;
        int value = items[i].second;

        int skip = solve(items, i + 1, capacity, memo);

        if (weight <= capacity) {
            int take = value +
                solve(items, i + 1, capacity - weight, memo);

            if (take > skip) {
                c.push_back(i);
                capacity -= weight;
            }
        }
    }

    return best;
}