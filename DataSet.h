#pragma once
#include <vector>
#include <string>
#include <utility>
using namespace std;

struct DataSet {
    string name;
    vector<pair<int, int>> items;
    int capacity;
    int expected;
};

inline vector<DataSet> GenerateDataSets() {
    return {
        // Pashkevich: тест 1 - небольшой набор
        {"BruteForce Best",
         {{2, 3}, {3, 4}, {4, 5}},
         5, 7},

         // Pashkevich: тест 2 - проверка оптимальности
         {"Pashkevich Greedy Trap",
          {{10, 60}, {20, 100}, {30, 120}},
          50, 220},

          // Pashkevich: тест 3 - больше предметов
          {"Pashkevich Medium",
           {
               {2, 3}, {3, 7}, {4, 8},
               {5, 9}, {9, 14}, {7, 12},
               {6, 11}, {8, 13}, {1, 2},
               {10, 17}, {12, 20}, {11, 18},
               {3, 6}, {5, 10}, {4, 7},
               {2, 5}, {9, 16}, {7, 13}
           },
           45, 87},

        // Prokudin: небольшой набор;
        {"Prokudin Small",
         {{2, 3}, {3, 4}, {4, 5}, {5, 8}},
         8, 12},

        // Prokudin: большая вместимость, но мало полезных состояний.
        // Все предметы весят одинаково; выбираем три самых дорогих.
        {"Prokudin Sparse Large Capacity",
         {{300000000, 10}, {300000000, 20}, {300000000, 30},
          {300000000, 40}, {300000000, 50}, {300000000, 60},
          {300000000, 70}, {300000000, 80}},
         1000000000, 210},

        // Prokudin: вес равен стоимости, все суммы от 0 до 4095 различны.
        // Доминируемых состояний нет: в конце остаются 4096 состояний.
        {"Prokudin Dense Frontier",
         {{1, 1}, {2, 2}, {4, 4}, {8, 8}, {16, 16}, {32, 32},
          {64, 64}, {128, 128}, {256, 256}, {512, 512},
          {1024, 1024}, {2048, 2048}},
         4095, 4095},

        {"Abdrashitov: all items fit", {{2, 12}, {3, 15}, {5, 20}}, 10, 47},
        {"Abdrashitov: greedy is not optimal", {{10, 60}, {20, 100}, {30, 120}}, 50, 220},
        {"Abdrashitov: no item fits", {{6, 30}, {7, 35}, {8, 40}}, 5, 0}
    };
}
