#pragma once
#include <string>
#include "EventRecorder.h"

using namespace std;

class MetricsEngine {
public:
    string fullReport(const EventRecorder& rec, const string& name, int inputSize) const;
    string oneLiner(const EventRecorder& rec, const string& name) const;
private:
    string guessComplexity(int cmps, int n) const;
};
