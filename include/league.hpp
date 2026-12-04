#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <curl/curl.h>

using namespace std;

class League {
private:
    unordered_map<int, string> league;
    vector<int> insertion_order;

    void add_league(int id, string name);

public:
    void initialize();
    void show_league();
    void standings(string league_id);
};
