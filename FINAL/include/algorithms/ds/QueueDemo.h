#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class QueueDemo : public IAlgorithm {
public:
    QueueDemo(vector<int> vals);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Queue (FIFO)"; }
    string key()  const override { return "queue"; }
private:
    vector<int> vals;
    vector<int> q;
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
