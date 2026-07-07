#include "core/TimelineManager.h"

TimelineManager::TimelineManager() : cursor(-1) {}

void TimelineManager::load(const vector<Event>& e) {
    events = e;
    cursor = events.empty() ? -1 : 0;
}

bool TimelineManager::forward() {
    if (events.empty() || cursor >= (int)events.size()-1) return false;
    cursor++;
    return true;
}

bool TimelineManager::backward() {
    if (cursor <= 0) return false;
    cursor--;
    return true;
}

bool TimelineManager::goTo(int step) {
    int i = step - 1;
    if (i < 0 || i >= (int)events.size()) return false;
    cursor = i;
    return true;
}

void TimelineManager::rewind() {
    if (!events.empty()) cursor = 0;
}

const Event* TimelineManager::current() const {
    if (cursor < 0 || cursor >= (int)events.size()) return nullptr;
    return &events[cursor];
}

bool TimelineManager::hasEvents() const { return !events.empty(); }
bool TimelineManager::atEnd()     const { return !events.empty() && cursor == (int)events.size()-1; }
bool TimelineManager::atStart()   const { return cursor == 0; }
int  TimelineManager::pos()       const { return cursor + 1; }
int  TimelineManager::size()      const { return (int)events.size(); }

vector<const Event*> TimelineManager::filterBy(EventType t) const {
    vector<const Event*> res;
    for (auto& e : events)
        if (e.type == t) res.push_back(&e);
    return res;
}

void TimelineManager::clear() {
    events.clear();
    cursor = -1;
}
