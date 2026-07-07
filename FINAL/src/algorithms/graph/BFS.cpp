#include "algorithms/graph/BFS.h"
#include <queue>
#include <set>
#include <sstream>

BFS::BFS(map<int,vector<int>> g, int s) : graph(move(g)), start(s) {}

Event BFS::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = visited; e.info = info;
    return e;
}

void BFS::run(function<void(const Event&)> emit) {
    queue<int> q;
    set<int>   seen;
    vector<int> qView;

    q.push(start); seen.insert(start); qView.push_back(start);
    emit(makeEvent(EventType::Enqueue, "Start: enqueue node " + to_string(start)));

    while (!q.empty()) {
        int cur = q.front(); q.pop();
        qView.erase(qView.begin());
        visited.push_back(cur);

        emit(makeEvent(EventType::Dequeue, "Dequeued node " + to_string(cur), {{"node",to_string(cur)}}));
        emit(makeEvent(EventType::NodeVisit, "Visiting node " + to_string(cur), {{"node",to_string(cur)}}));

        if (graph.count(cur)) {
            for (int nb : graph.at(cur)) {
                if (!seen.count(nb)) {
                    seen.insert(nb); q.push(nb); qView.push_back(nb);
                    emit(makeEvent(EventType::Enqueue, "Enqueue " + to_string(nb) + " (found from " + to_string(cur) + ")", {{"node",to_string(nb)}}));
                }
            }
        }
    }
    emit(makeEvent(EventType::Completion, "BFS done"));
}
