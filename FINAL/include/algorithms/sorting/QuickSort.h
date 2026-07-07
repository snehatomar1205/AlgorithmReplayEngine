#pragma once
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

class QuickSort : public IAlgorithm {
public:
    QuickSort(vector<int> arr);
    void   run(function<void(const Event&)> emitFn) override;
    string name() const override { return "Quick Sort"; }
    string key()  const override { return "quick"; }
private:
    vector<int>                  arr;
    function<void(const Event&)> emit;
    int                          depth;
    void  qsort(int lo, int hi);
    int   partition(int lo, int hi);
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
