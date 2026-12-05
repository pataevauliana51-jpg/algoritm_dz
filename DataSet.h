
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
           45, 87}

    };
}
