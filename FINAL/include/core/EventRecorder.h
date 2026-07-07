#pragma once
#include <vector>
#include <map>
#include <functional>
#include "Event.h"

using namespace std;

class EventRecorder {
public:
    EventRecorder();
    void record(Event e);
    const vector<Event>& all() const;
    int  count(EventType t) const;
    int  total() const;
    void clear();
    function<void(const Event&)> emitter();
private:
    vector<Event>       events;
    map<EventType,int>  counts;
    int                 step;
};
