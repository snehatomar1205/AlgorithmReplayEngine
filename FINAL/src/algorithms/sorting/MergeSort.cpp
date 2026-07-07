#include "algorithms/sorting/MergeSort.h"
#include <sstream>

MergeSort::MergeSort(vector<int> a) : arr(move(a)), depth(0) {}

Event MergeSort::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = arr; e.info = info;
    return e;
}

void MergeSort::run(function<void(const Event&)> emitFn) {
    emit  = emitFn;
    depth = 0;
    msort(0, (int)arr.size()-1);
    emit(makeEvent(EventType::Completion, "Merge Sort done"));
}

void MergeSort::msort(int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi-lo)/2;
    depth++;
    emit(makeEvent(EventType::RecursiveCall,
        "Split [" + to_string(lo) + ".." + to_string(hi) + "] at " + to_string(mid) + " (depth " + to_string(depth) + ")",
        {{"lo",to_string(lo)},{"hi",to_string(hi)},{"depth",to_string(depth)}}));
    msort(lo, mid);
    msort(mid+1, hi);
    merge(lo, mid, hi);
    depth--;
    emit(makeEvent(EventType::RecursiveReturn, "Merged [" + to_string(lo) + ".." + to_string(hi) + "]"));
}

void MergeSort::merge(int lo, int mid, int hi) {
    vector<int> L(arr.begin()+lo, arr.begin()+mid+1);
    vector<int> R(arr.begin()+mid+1, arr.begin()+hi+1);
    int i=0, j=0, k=lo;
    while (i < (int)L.size() && j < (int)R.size()) {
        emit(makeEvent(EventType::Comparison, "Compare " + to_string(L[i]) + " vs " + to_string(R[j])));
        arr[k] = (L[i] <= R[j]) ? L[i++] : R[j++];
        emit(makeEvent(EventType::Assignment, "Placed " + to_string(arr[k]) + " at [" + to_string(k) + "]"));
        k++;
    }
    while (i < (int)L.size()) { arr[k] = L[i++]; emit(makeEvent(EventType::Assignment, "Copied " + to_string(arr[k++]) + " from left")); }
    while (j < (int)R.size()) { arr[k] = R[j++]; emit(makeEvent(EventType::Assignment, "Copied " + to_string(arr[k++]) + " from right")); }
}
