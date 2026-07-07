#pragma once
#include <string>
#include <vector>
#include "core/ReplayController.h"

using namespace std;

class CLI {
public:
    void start();
private:
    ReplayController ctrl;
    void showBanner() const;
    void showPrompt() const;
    void showHelp()   const;
    string handle(const string& cmd, const vector<string>& args);
};
