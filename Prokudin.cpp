#include "Participants.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

int sparseDP(vector<pair<int, int>>& items, int capacity)
{
    if (capacity < 0) return 0;
    vector<pair<int, int>> states = {{0, 0}};

    for (const auto& item : items) {
        const int weight = item.first;
        const int value = item.second;
        if (weight < 0 || value < 0) {
            throw invalid_argument("Вес и стоимость должны быть неотрицательными");
        }

        vector<pair<int, int>> candidates = states;
        for (const auto& state : states) {
            if (weight <= capacity - state.first) {
                const long long newValue = static_cast<long long>(state.second) + value;
                if (newValue > numeric_limits<int>::max()) {
                    throw overflow_error("Оптимальная стоимость не помещается в int");
                }
                candidates.push_back({state.first + weight, static_cast<int>(newValue)});
            }
        }
        sort(candidates.begin(), candidates.end(),
            [](const pair<int, int>& a, const pair<int, int>& b) {
                if (a.first != b.first) return a.first < b.first;
                return a.second > b.second;
            });

        states.clear();
        int bestValue = -1;
        for (const auto& state : candidates) {
            if (state.second > bestValue) {
                states.push_back(state);
                bestValue = state.second;
            }
        }
    }
    return states.back().second;
}
