#include "algorithms/graph/DFS.h"
#include <sstream>

DFS::DFS(map<int,vector<int>> g, int s) : graph(move(g)), start(s), depth(0) {}

Event DFS::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = visited; e.info = info;
    return e;
}

void DFS::run(function<void(const Event&)> emitFn) {
    emit = emitFn; depth = 0; seen.clear(); visited.clear();
    go(start);
    emit(makeEvent(EventType::Completion, "DFS done"));
}

void DFS::go(int node) {
    seen.insert(node); depth++;
    emit(makeEvent(EventType::RecursiveCall, "Enter node " + to_string(node) + " depth=" + to_string(depth), {{"node",to_string(node)},{"depth",to_string(depth)}}));
    visited.push_back(node);
    emit(makeEvent(EventType::NodeVisit, "Visiting node " + to_string(node), {{"node",to_string(node)}}));

    if (graph.count(node)) {
        for (int nb : graph.at(node)) {
            if (!seen.count(nb)) go(nb);
            else emit(makeEvent(EventType::NodeVisit, "Node " + to_string(nb) + " already visited"));
        }
    }
    depth--;
    emit(makeEvent(EventType::RecursiveReturn, "Backtrack from node " + to_string(node)));
}
