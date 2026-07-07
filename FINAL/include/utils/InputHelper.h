#pragma once
#include <vector>
#include <map>
#include <string>
#include <tuple>
#include <utility>

using namespace std;

struct InputHelper {
    static vector<int>                               getArray(const string& prompt, const vector<int>& def);
    static pair<map<int,vector<int>>, int>           getGraph(const string& algo);
    static tuple<map<int,vector<pair<int,int>>>,int,int> getWeightedGraph();
    static int getStartNode(int n);
private:
    static bool parseInt(const string& s, int& out);
    static void line();
};
