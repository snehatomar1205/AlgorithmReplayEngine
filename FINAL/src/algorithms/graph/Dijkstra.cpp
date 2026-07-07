#include "algorithms/graph/Dijkstra.h"
#include <queue>
#include <limits>
#include <sstream>

static const int INF = numeric_limits<int>::max();

Dijkstra::Dijkstra(map<int,vector<pair<int,int>>> g, int s, int nodes)
    : graph(move(g)), start(s), n(nodes) {
    dist.assign(n, INF);
}

string Dijkstra::distStr() const {
    ostringstream s;
    s << "[";
    for (int i = 0; i < (int)dist.size(); i++) {
        s << (dist[i] == INF ? "INF" : to_string(dist[i]));
        if (i < (int)dist.size()-1) s << ",";
    }
    s << "]";
    return s.str();
}

Event Dijkstra::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg;
    for (int d : dist) e.data.push_back(d == INF ? -1 : d);
    e.info = info;
    return e;
}

void Dijkstra::run(function<void(const Event&)> emit) {
    using P = pair<int,int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    dist[start] = 0;
    pq.push({0, start});
    emit(makeEvent(EventType::Assignment, "Init distances — source=" + to_string(start) + " dist=" + distStr()));

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;

        emit(makeEvent(EventType::NodeVisit, "Processing node " + to_string(u) + " dist=" + to_string(d), {{"node",to_string(u)}}));

        if (!graph.count(u)) continue;
        for (auto& [v, w] : graph.at(u)) {
            int nd = dist[u] + w;
            ostringstream msg;
            msg << "Edge " << u << "->" << v << " weight=" << w << " | dist[" << v << "]: "
                << (dist[v]==INF?"INF":to_string(dist[v])) << " -> " << nd;
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
                emit(makeEvent(EventType::EdgeRelaxation, msg.str() + " UPDATED", {{"from",to_string(u)},{"to",to_string(v)}}));
                emit(makeEvent(EventType::Assignment, "dist[] = " + distStr()));
            } else {
                emit(makeEvent(EventType::EdgeRelaxation, msg.str() + " (no change)"));
            }
        }
    }
    emit(makeEvent(EventType::Completion, "Dijkstra done — final dist=" + distStr()));
}
