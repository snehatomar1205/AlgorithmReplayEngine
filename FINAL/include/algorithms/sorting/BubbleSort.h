#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class BubbleSort : public IAlgorithm {
public:
    BubbleSort(vector<int> arr);
    void   run(function<void(const Event&)> emit) override;
    string name() const override { return "Bubble Sort"; }
    string key()  const override { return "bubble"; }
private:
    vector<int> arr;
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
