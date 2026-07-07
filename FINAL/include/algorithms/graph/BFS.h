#pragma once
#include <vector>
#include <map>
#include <string>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class BFS : public IAlgorithm {
public:
    BFS(map<int,vector<int>> graph, int start);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Breadth-First Search"; }
    string key()  const override { return "bfs"; }
private:
    map<int,vector<int>> graph;
    int                  start;
    vector<int>          visited;
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
