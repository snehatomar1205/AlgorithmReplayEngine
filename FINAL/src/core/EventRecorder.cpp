#include "core/EventRecorder.h"

EventRecorder::EventRecorder() : step(0) {}

void EventRecorder::record(Event e) {
    e.stepNumber = ++step;
    counts[e.type]++;
    events.push_back(move(e));
}

const vector<Event>& EventRecorder::all() const { return events; }

int EventRecorder::count(EventType t) const {
    auto it = counts.find(t);
    return it != counts.end() ? it->second : 0;
}

int EventRecorder::total() const { return (int)events.size(); }

void EventRecorder::clear() {
    events.clear();
    counts.clear();
    step = 0;
}

function<void(const Event&)> EventRecorder::emitter() {
    return [this](const Event& e) { record(e); };
}
