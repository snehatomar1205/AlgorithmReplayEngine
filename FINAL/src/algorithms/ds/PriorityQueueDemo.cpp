#include "algorithms/ds/PriorityQueueDemo.h"
#include <queue>
#include <algorithm>

PriorityQueueDemo::PriorityQueueDemo(vector<int> v) : vals(move(v)) {}

Event PriorityQueueDemo::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = heap; e.info = info;
    return e;
}

void PriorityQueueDemo::run(function<void(const Event&)> emit) {
    heap.clear();
    priority_queue<int> pq;
    emit(makeEvent(EventType::Push, "Priority Queue ready (max-heap)"));

    for (int v : vals) {
        pq.push(v);
        heap.push_back(v);
        make_heap(heap.begin(), heap.end());
        emit(makeEvent(EventType::Push, "INSERT " + to_string(v) + " | max=" + to_string(pq.top()), {{"value",to_string(v)}}));
    }

    while (!pq.empty()) {
        int mx = pq.top(); pq.pop();
        auto it = find(heap.begin(), heap.end(), mx);
        if (it != heap.end()) heap.erase(it);
        make_heap(heap.begin(), heap.end());
        emit(makeEvent(EventType::Pop, "EXTRACT-MAX = " + to_string(mx) + " | remaining=" + to_string(pq.size()), {{"value",to_string(mx)}}));
    }
    emit(makeEvent(EventType::Completion, "Priority Queue demo done"));
}
