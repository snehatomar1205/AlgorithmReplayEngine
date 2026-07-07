#pragma once
#include <memory>
#include <string>
#include <map>
#include <functional>
#include <vector>
#include "IAlgorithm.h"

using namespace std;

class AlgorithmFactory {
public:
    using MakeFn = function<unique_ptr<IAlgorithm>()>;
    AlgorithmFactory();
    unique_ptr<IAlgorithm> make(const string& key) const;
    bool           knows(const string& key) const;
    vector<string> keys() const;
private:
    void setup();
    void add(const string& key, MakeFn fn);
    map<string,MakeFn> makers;
};
