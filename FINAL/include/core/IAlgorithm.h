#pragma once
#include <string>
#include <functional>
#include "Event.h"

using namespace std;

class IAlgorithm {
public:
    virtual ~IAlgorithm() = default;
    virtual void   run(function<void(const Event&)> emit) = 0;
    virtual string name() const = 0;
    virtual string key()  const = 0;
};
