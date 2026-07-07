#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class MergeSort : public IAlgorithm {
public:
    MergeSort(vector<int> arr);
    void   run(function<void(const Event&)> emitFn) override;
    string name() const override { return "Merge Sort"; }
    string key()  const override { return "merge"; }
private:
    vector<int>                  arr;
    function<void(const Event&)> emit;
    int                          depth;
    void  msort(int lo, int hi);
    void  merge(int lo, int mid, int hi);
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
