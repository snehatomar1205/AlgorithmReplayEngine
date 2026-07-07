#include "algorithms/sorting/InsertionSort.h"
#include <sstream>

InsertionSort::InsertionSort(vector<int> a) : arr(move(a)) {}

Event InsertionSort::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = arr; e.info = info;
    return e;
}

void InsertionSort::run(function<void(const Event&)> emit) {
    int n = (int)arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        emit(makeEvent(EventType::Assignment, "Picked key=" + to_string(key) + " from index " + to_string(i), {{"key",to_string(key)}}));

        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            emit(makeEvent(EventType::Comparison, to_string(arr[j]) + " > key=" + to_string(key) + " — shift right"));
            arr[j+1] = arr[j];
            emit(makeEvent(EventType::Assignment, "Shifted " + to_string(arr[j+1]) + " to position " + to_string(j+1)));
            j--;
        }
        arr[j+1] = key;
        emit(makeEvent(EventType::Assignment, "Placed key=" + to_string(key) + " at position " + to_string(j+1)));
    }
    emit(makeEvent(EventType::Completion, "Insertion Sort done"));
}
