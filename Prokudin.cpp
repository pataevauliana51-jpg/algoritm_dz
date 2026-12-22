#include "Participants.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

int sparseDP(vector<pair<int, int>>& items, int capacity, vector<int>& selected)
{
    selected.clear();
    if (capacity < 0) return 0;

    struct Selection {
        int itemIndex;
        size_t previous;
    };
    struct State {
        int weight;
        int value;
        size_t selection;
        bool tookCurrentItem;
    };

    // Нулевая запись обозначает пустой набор.
    vector<Selection> selections = {{-1, 0}};
    vector<State> states = {{0, 0, 0, false}};

    for (size_t index = 0; index < items.size(); ++index) {
        const auto [weight, value] = items[index];
        if (weight < 0 || value < 0) {
            throw invalid_argument("Вес и стоимость должны быть неотрицательными");
        }

        vector<State> candidates = states;
        for (const auto& state : states) {
            if (weight <= capacity - state.weight) {
                const long long newValue = static_cast<long long>(state.value) + value;
                if (newValue > numeric_limits<int>::max()) {
                    throw overflow_error("Оптимальная стоимость не помещается в int");
                }
                candidates.push_back({state.weight + weight, static_cast<int>(newValue),
                                      state.selection, true});
            }
        }
        sort(candidates.begin(), candidates.end(),
            [](const State& a, const State& b) {
                if (a.weight != b.weight) return a.weight < b.weight;
                if (a.value != b.value) return a.value > b.value;
                return a.tookCurrentItem < b.tookCurrentItem;
            });

        states.clear();
        int bestValue = -1;
        for (auto state : candidates) {
            if (state.value > bestValue) {
                // Запоминаем переход только для состояний, оставшихся после отсечения.
                if (state.tookCurrentItem) {
                    selections.push_back({static_cast<int>(index), state.selection});
                    state.selection = selections.size() - 1;
                    state.tookCurrentItem = false;
                }
                states.push_back(state);
                bestValue = state.value;
            }
        }
    }
    for (size_t node = states.back().selection; node != 0; node = selections[node].previous)
        selected.push_back(selections[node].itemIndex);
    reverse(selected.begin(), selected.end());
    return states.back().value;
}
