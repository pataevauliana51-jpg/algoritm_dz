#pragma once
#include <vector>
#include <utility>
using namespace std;
using Participant = int (*)(vector<pair<int, int>>&, int);
int bruteForce(vector<pair<int, int>>& items, int capacity);
int topDown(vector<pair<int, int>>& items, int capacity);
int greedy(vector<pair<int, int>>& items, int capacity);
int sparseDP(vector<pair<int, int>>& items, int capacity);