#include "algorithms/ds/StackDemo.h"

StackDemo::StackDemo(vector<int> v) : vals(move(v)) {}

Event StackDemo::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = stk; e.info = info;
    return e;
}

void StackDemo::run(function<void(const Event&)> emit) {
    stk.clear();
    emit(makeEvent(EventType::Push, "Stack ready (LIFO — top is rightmost)"));

    for (int v : vals) {
        stk.push_back(v);
        emit(makeEvent(EventType::Push, "PUSH " + to_string(v) + " | top=" + to_string(v) + " size=" + to_string(stk.size()), {{"value",to_string(v)}}));
    }

    int pops = (int)vals.size() / 2;
    for (int i = 0; i < pops && !stk.empty(); i++) {
        int top = stk.back(); stk.pop_back();
        emit(makeEvent(EventType::Pop, "POP " + to_string(top) + " | size now=" + to_string(stk.size()), {{"value",to_string(top)}}));
    }
    emit(makeEvent(EventType::Completion, "Stack demo done"));
}
