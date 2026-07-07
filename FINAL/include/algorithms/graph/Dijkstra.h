#pragma once
#include <vector>
#include <map>
#include <string>
#include <functional>
#include <utility>
#include "core/IAlgorithm.h"

using namespace std;

class Dijkstra : public IAlgorithm {
public:
    Dijkstra(map<int,vector<pair<int,int>>> graph, int start, int n);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Dijkstra's Algorithm"; }
    string key()  const override { return "dijkstra"; }
private:
    map<int,vector<pair<int,int>>> graph;
    int                            start;
    int                            n;
    vector<int>                    dist;
    string distStr() const;
    Event  makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
