#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class StackDemo : public IAlgorithm {
public:
    StackDemo(vector<int> vals);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Stack (LIFO)"; }
    string key()  const override { return "stack"; }
private:
    vector<int> vals;
    vector<int> stk;
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
