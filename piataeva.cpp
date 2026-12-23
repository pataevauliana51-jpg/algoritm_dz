#include <iostream>
#include <chrono>
#include <string>
#include "DataSet.h"
#include "Participants.h"
using namespace std;
using namespace chrono;
int main() {
    struct Alg {
        string name;
        string student;
        Participant func;
    };
    Alg algs[] = {
        {"BruteForce", "Pashkevich", bruteForce},
        {"TopDown", "Sazhina", topDown},
        {"Greedy", "Abdrashitov", greedy},
        {"SparseDP", "Prokudin", sparseDP}
    };
    auto tests = GenerateDataSets();
    int i = 1;
    for (auto& test : tests) {
        cout << "Test " << i << ": " << test.name << endl;
        for (auto& a : algs) {
            if (a.name == "BruteForce" && test.items.size() > 25) {
                cout << a.name << " " << a.student << ": пропускаем слишком много предметов" << endl;
                continue;
            }
            auto copy = test.items;
            vector<int> selected;
            auto start = steady_clock::now();
            int result = a.func(copy, test.capacity, selected);
            auto end = steady_clock::now();
            auto time = duration<double, micro>(end - start);
            cout << a.name << " " << a.student
                 << ": " << time.count() << " mcs"
                 << ", result=" << result << endl;
            for (int index : selected) {
                cout << "(" << test.items[index].first << "," << test.items[index].second << ") ";
            }
            cout << endl;
        }
        cout << endl;
        i++;
    }
    return 0;
}