#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class PriorityQueueDemo : public IAlgorithm {
public:
    PriorityQueueDemo(vector<int> vals);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Priority Queue (Max-Heap)"; }
    string key()  const override { return "pqueue"; }
private:
    vector<int> vals;
    vector<int> heap;
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
