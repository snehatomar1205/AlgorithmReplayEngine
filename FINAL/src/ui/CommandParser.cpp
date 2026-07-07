#include "ui/CommandParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

Cmd CommandParser::parse(const string& line) {
    Cmd res;
    auto tokens = split(line);
    if (tokens.empty()) return res;
    res.name = lower(tokens[0]);
    for (int i = 1; i < (int)tokens.size(); i++)
        res.args.push_back(lower(tokens[i]));
    return res;
}

string CommandParser::lower(const string& s) {
    string out = s;
    transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return tolower(c); });
    return out;
}

vector<string> CommandParser::split(const string& s) {
    vector<string> tokens;
    istringstream ss(s);
    string t;
    while (ss >> t) tokens.push_back(t);
    return tokens;
}
