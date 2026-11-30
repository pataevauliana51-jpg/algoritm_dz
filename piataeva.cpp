#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <utility>
using namespace std;
using namespace chrono;
int main() {
    struct Alg {
        string name;
        string student;
        int (*func)(vector<pair<int, int>>&, int);
    };
    vector<pair<int, int>> items1 = {
        {2, 3},
        {3, 4},
        {4, 5}
    };
    int capacity1 = 5;
    vector<pair<vector<pair<int, int>>, int>> tests = {
        {items1, capacity1}
    };
    return 0;
}