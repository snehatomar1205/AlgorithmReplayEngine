#include "algorithms/sorting/BubbleSort.h"
#include <sstream>

BubbleSort::BubbleSort(vector<int> a) : arr(move(a)) {}

Event BubbleSort::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = arr; e.info = info;
    return e;
}

void BubbleSort::run(function<void(const Event&)> emit) {
    int n = (int)arr.size();
    for (int pass = 0; pass < n-1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n-pass-1; j++) {
            ostringstream msg;
            msg << "Compare [" << j << "]=" << arr[j] << " and [" << j+1 << "]=" << arr[j+1];
            emit(makeEvent(EventType::Comparison, msg.str(), {{"i",to_string(j)},{"j",to_string(j+1)}}));

            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                swapped = true;
                ostringstream sm;
                sm << "Swapped positions " << j << " and " << j+1;
                emit(makeEvent(EventType::Swap, sm.str(), {{"i",to_string(j)},{"j",to_string(j+1)}}));
            }
        }
        if (!swapped) break;
    }
    emit(makeEvent(EventType::Completion, "Bubble Sort done — array is sorted"));
}
