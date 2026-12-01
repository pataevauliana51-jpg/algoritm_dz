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
        {"BruteForce Best", {{2, 3}, {3, 4}, {4, 5}}, 5, 7}
    };
}