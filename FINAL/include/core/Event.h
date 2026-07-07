#pragma once
#include <string>
#include <vector>
#include <map>

using namespace std;

enum class EventType {
    Comparison, Swap, Assignment,
    NodeVisit, EdgeRelaxation,
    Push, Pop, Enqueue, Dequeue,
    PivotSelection, RecursiveCall, RecursiveReturn,
    TreeTraversal, Completion
};

inline string typeToStr(EventType t) {
    if (t == EventType::Comparison)      return "COMPARE";
    if (t == EventType::Swap)            return "SWAP";
    if (t == EventType::Assignment)      return "ASSIGN";
    if (t == EventType::NodeVisit)       return "VISIT";
    if (t == EventType::EdgeRelaxation)  return "RELAX";
    if (t == EventType::Push)            return "PUSH";
    if (t == EventType::Pop)             return "POP";
    if (t == EventType::Enqueue)         return "ENQUEUE";
    if (t == EventType::Dequeue)         return "DEQUEUE";
    if (t == EventType::PivotSelection)  return "PIVOT";
    if (t == EventType::RecursiveCall)   return "CALL";
    if (t == EventType::RecursiveReturn) return "RETURN";
    if (t == EventType::TreeTraversal)   return "TREE";
    if (t == EventType::Completion)      return "DONE";
    return "???";
}

struct Event {
    int                 stepNumber;
    EventType           type;
    string              algoName;
    string              message;
    vector<int>         data;
    map<string,string>  info;

    Event() : stepNumber(0), type(EventType::Comparison) {}
};
