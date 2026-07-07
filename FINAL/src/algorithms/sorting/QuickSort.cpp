#include "algorithms/sorting/QuickSort.h"
#include <sstream>

QuickSort::QuickSort(vector<int> a) : arr(move(a)), depth(0) {}

Event QuickSort::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = arr; e.info = info;
    return e;
}

void QuickSort::run(function<void(const Event&)> emitFn) {
    emit  = emitFn;
    depth = 0;
    qsort(0, (int)arr.size()-1);
    emit(makeEvent(EventType::Completion, "Quick Sort done"));
}

void QuickSort::qsort(int lo, int hi) {
    if (lo >= hi) return;
    depth++;
    emit(makeEvent(EventType::RecursiveCall, "Sort [" + to_string(lo) + ".." + to_string(hi) + "] depth=" + to_string(depth)));
    int p = partition(lo, hi);
    qsort(lo, p-1);
    qsort(p+1, hi);
    depth--;
    emit(makeEvent(EventType::RecursiveReturn, "Done [" + to_string(lo) + ".." + to_string(hi) + "]"));
}

int QuickSort::partition(int lo, int hi) {
    int pivot = arr[hi];
    emit(makeEvent(EventType::PivotSelection, "Pivot = " + to_string(pivot) + " at [" + to_string(hi) + "]", {{"pivot",to_string(pivot)}}));
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        emit(makeEvent(EventType::Comparison, "[" + to_string(j) + "]=" + to_string(arr[j]) + " vs pivot=" + to_string(pivot)));
        if (arr[j] <= pivot) {
            i++;
            if (i != j) {
                swap(arr[i], arr[j]);
                emit(makeEvent(EventType::Swap, "Swapped [" + to_string(i) + "] and [" + to_string(j) + "]"));
            }
        }
    }
    swap(arr[i+1], arr[hi]);
    emit(makeEvent(EventType::Swap, "Pivot " + to_string(pivot) + " placed at [" + to_string(i+1) + "]"));
    return i+1;
}
