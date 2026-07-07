#pragma once
#include <vector>
#include <map>
#include <set>
#include <string>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class DFS : public IAlgorithm {
public:
    DFS(map<int,vector<int>> graph, int start);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Depth-First Search"; }
    string key()  const override { return "dfs"; }
private:
    map<int,vector<int>>         graph;
    int                          start;
    function<void(const Event&)> emit;
    set<int>                     seen;
    vector<int>                  visited;
    int                          depth;
    void  go(int node);
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
