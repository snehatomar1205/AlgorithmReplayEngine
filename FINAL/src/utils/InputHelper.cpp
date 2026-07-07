#include "utils/InputHelper.h"
#include <iostream>
#include <sstream>
#include <algorithm>

void InputHelper::line() {
    cout << "  ------------------------------------------\n";
}

bool InputHelper::parseInt(const string& s, int& out) {
    try { size_t p; out = stoi(s, &p); return p == s.size(); }
    catch (...) { return false; }
}

vector<int> InputHelper::getArray(const string& prompt, const vector<int>& def) {
    line();
    cout << "  " << prompt << "\n";
    cout << "  Enter space-separated numbers, or press Enter for default [";
    for (int i = 0; i < (int)def.size(); i++) { cout << def[i]; if (i < (int)def.size()-1) cout << ","; }
    cout << "]\n";
    line();
    cout << "  >> ";

    string input;
    getline(cin, input);

    if (input.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "  Using default.\n\n";
        return def;
    }

    vector<int> result;
    istringstream ss(input);
    string tok;
    while (ss >> tok) {
        int v;
        if (parseInt(tok, v)) result.push_back(v);
        else cout << "  Skipped '" << tok << "'\n";
    }

    if (result.empty()) { cout << "  Nothing valid entered, using default.\n\n"; return def; }
    if ((int)result.size() > 20) { result.resize(20); cout << "  Trimmed to 20 elements.\n"; }

    cout << "  Got: [";
    for (int i = 0; i < (int)result.size(); i++) { cout << result[i]; if (i < (int)result.size()-1) cout << ","; }
    cout << "]\n\n";
    return result;
}

pair<map<int,vector<int>>, int> InputHelper::getGraph(const string& algo) {
    line();
    cout << "  Graph setup for " << algo << "\n";
    line();

    int n = 0;
    while (n < 2) {
        cout << "  How many nodes? (2-10, or Enter for default 6-node graph): ";
        string s; getline(cin, s);
        if (s.find_first_not_of(" \t\r\n") == string::npos) {
            cout << "  Using default graph.\n\n";
            return {{{0,{1,2}},{1,{0,3,4}},{2,{0,4}},{3,{1}},{4,{1,2,5}},{5,{4}}}, 0};
        }
        if (!parseInt(s, n) || n < 2 || n > 10) { cout << "  Enter a number 2-10.\n"; n = 0; }
    }

    map<int,vector<int>> graph;
    for (int i = 0; i < n; i++) graph[i] = {};

    cout << "  Nodes are 0 to " << n-1 << "\n";
    cout << "  Enter edges one per line as: from to  (e.g. 0 1)\n";
    cout << "  Type 'done' when finished.\n\n";

    int ec = 0;
    while (true) {
        cout << "  edge " << ec+1 << ": ";
        string s; getline(cin, s);
        if (s.find_first_not_of(" \t\r\n") == string::npos || s == "done") break;
        istringstream ss(s);
        int u, v;
        if (!(ss >> u >> v)) { cout << "  Format: from to\n"; continue; }
        if (u < 0 || u >= n || v < 0 || v >= n) { cout << "  Nodes must be 0 to " << n-1 << "\n"; continue; }
        if (u == v) { cout << "  No self-loops.\n"; continue; }
        graph[u].push_back(v); graph[v].push_back(u);
        cout << "  Added " << u << " -- " << v << "\n";
        ec++;
    }

    if (ec == 0) {
        cout << "  No edges entered, using default graph.\n\n";
        return {{{0,{1,2}},{1,{0,3,4}},{2,{0,4}},{3,{1}},{4,{1,2,5}},{5,{4}}}, 0};
    }
    cout << "\n";
    return {graph, getStartNode(n)};
}

tuple<map<int,vector<pair<int,int>>>, int, int> InputHelper::getWeightedGraph() {
    line();
    cout << "  Weighted graph setup for Dijkstra\n";
    line();

    int n = 0;
    while (n < 2) {
        cout << "  How many nodes? (2-10, or Enter for default): ";
        string s; getline(cin, s);
        if (s.find_first_not_of(" \t\r\n") == string::npos) {
            cout << "  Using default weighted graph.\n\n";
            return {{{0,{{1,4},{2,2}}},{1,{{0,4},{3,2}}},{2,{{0,2},{3,1}}},{3,{{1,2},{2,1},{4,3},{5,5}}},{4,{{3,3}}},{5,{{3,5}}}}, 0, 6};
        }
        if (!parseInt(s, n) || n < 2 || n > 10) { cout << "  Enter a number 2-10.\n"; n = 0; }
    }

    map<int,vector<pair<int,int>>> graph;
    for (int i = 0; i < n; i++) graph[i] = {};

    cout << "  Nodes are 0 to " << n-1 << "\n";
    cout << "  Enter edges as: from to weight  (e.g. 0 1 4)\n";
    cout << "  Edges are one-way. Type 'done' when finished.\n\n";

    int ec = 0;
    while (true) {
        cout << "  edge " << ec+1 << ": ";
        string s; getline(cin, s);
        if (s.find_first_not_of(" \t\r\n") == string::npos || s == "done") break;
        istringstream ss(s);
        int u, v, w;
        if (!(ss >> u >> v >> w)) { cout << "  Format: from to weight\n"; continue; }
        if (u < 0 || u >= n || v < 0 || v >= n) { cout << "  Nodes must be 0 to " << n-1 << "\n"; continue; }
        if (w < 0) { cout << "  Weight must be >= 0\n"; continue; }
        graph[u].push_back({v, w});
        cout << "  Added " << u << " -> " << v << " (w=" << w << ")\n";
        ec++;
    }

    if (ec == 0) {
        cout << "  No edges, using default.\n\n";
        return {{{0,{{1,4},{2,2}}},{1,{{0,4},{3,2}}},{2,{{0,2},{3,1}}},{3,{{1,2},{2,1},{4,3},{5,5}}},{4,{{3,3}}},{5,{{3,5}}}}, 0, 6};
    }
    cout << "\n";
    return {graph, getStartNode(n), n};
}

int InputHelper::getStartNode(int n) {
    int s = -1;
    while (s < 0 || s >= n) {
        cout << "  Start node (0-" << n-1 << ", or Enter for 0): ";
        string input; getline(cin, input);
        if (input.find_first_not_of(" \t\r\n") == string::npos) { s = 0; break; }
        if (!parseInt(input, s) || s < 0 || s >= n) { cout << "  Enter 0 to " << n-1 << "\n"; s = -1; }
    }
    cout << "  Starting from node " << s << "\n\n";
    return s;
}
