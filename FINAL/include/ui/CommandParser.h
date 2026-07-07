#pragma once
#include <string>
#include <vector>

using namespace std;

struct Cmd {
    string         name;
    vector<string> args;
    bool empty() const { return name.empty(); }
};

class CommandParser {
public:
    static Cmd     parse(const string& line);
private:
    static string         lower(const string& s);
    static vector<string> split(const string& s);
};
