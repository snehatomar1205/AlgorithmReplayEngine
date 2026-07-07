#include "algorithms/ds/QueueDemo.h"

QueueDemo::QueueDemo(vector<int> v) : vals(move(v)) {}

Event QueueDemo::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = q; e.info = info;
    return e;
}

void QueueDemo::run(function<void(const Event&)> emit) {
    q.clear();
    emit(makeEvent(EventType::Enqueue, "Queue ready (FIFO — front is leftmost)"));

    for (int v : vals) {
        q.push_back(v);
        emit(makeEvent(EventType::Enqueue, "ENQUEUE " + to_string(v) + " | front=" + to_string(q.front()) + " size=" + to_string(q.size()), {{"value",to_string(v)}}));
    }

    int deqs = (int)vals.size() / 2;
    for (int i = 0; i < deqs && !q.empty(); i++) {
        int front = q.front(); q.erase(q.begin());
        emit(makeEvent(EventType::Dequeue, "DEQUEUE " + to_string(front) + " | size now=" + to_string(q.size()), {{"value",to_string(front)}}));
    }
    emit(makeEvent(EventType::Completion, "Queue demo done"));
}
