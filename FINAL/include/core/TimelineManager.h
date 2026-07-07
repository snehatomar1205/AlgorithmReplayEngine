#pragma once
#include <vector>
#include "Event.h"

using namespace std;

class TimelineManager {
public:
    TimelineManager();
    void load(const vector<Event>& events);
    bool forward();
    bool backward();
    bool goTo(int step);
    void rewind();
    const Event* current() const;
    bool hasEvents() const;
    bool atEnd()     const;
    bool atStart()   const;
    int  pos()       const;
    int  size()      const;
    vector<const Event*> filterBy(EventType t) const;
    void clear();
private:
    vector<Event> events;
    int           cursor;
};
