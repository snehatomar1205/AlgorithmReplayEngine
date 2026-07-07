#pragma once
#include <string>
#include <vector>
#include "core/EventRecorder.h"
#include "core/TimelineManager.h"
#include "core/MetricsEngine.h"
#include "core/AlgorithmFactory.h"

using namespace std;

class ReplayController {
public:
    ReplayController();
    string runAlgo(const string& key);
    string next();
    string prev();
    string jump(int step);
    string rewind();
    string metrics() const;
    string filter(const string& typeName) const;
    string compare(const string& a, const string& b);
    bool   ready()      const;
    int    curStep()    const;
    int    totalSteps() const;
    string algoName()   const;
    string algoKey()    const;
    vector<string> algoList() const;
private:
    AlgorithmFactory factory;
    EventRecorder    recorder;
    TimelineManager  timeline;
    MetricsEngine    metrics_;
    string           lastName;
    string           lastKey;
    int              lastSize;
    string showEvent(const Event& e) const;
    string arrayStr(const vector<int>& arr) const;
};
