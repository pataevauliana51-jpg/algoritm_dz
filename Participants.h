#pragma once
#include <vector>
#include <utility>
using namespace std;
using Participant = int (*)(vector<pair<int, int>>&, int, vector<int>&);
int bruteForce(vector<pair<int, int>>& items, int capacity, vector<int>& selected);
int topDown(vector<pair<int, int>>& items, int capacity, vector<int>& selected);
int greedy(vector<pair<int, int>>& items, int capacity, vector<int>& selected);
int sparseDP(vector<pair<int, int>>& items, int capacity, vector<int>& selected);