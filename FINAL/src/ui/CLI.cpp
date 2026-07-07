#include "ui/CLI.h"
#include "ui/CommandParser.h"
#include <iostream>
#include <sstream>

void CLI::showBanner() const {
    cout << "\n";
    cout << "  +====================================================+\n";
    cout << "  |     Algorithm Replay & Analysis Engine             |\n";
    cout << "  |     C++17  |  Event-Driven  |  Step-by-Step        |\n";
    cout << "  +====================================================+\n";
    cout << "  Run an algorithm, then step through it event by event.\n";
    cout << "  Type 'help' to see all commands.\n\n";
}

void CLI::showPrompt() const {
    if (ctrl.ready()) {
        cout << "  [" << ctrl.algoKey() << " | " << ctrl.curStep() << "/" << ctrl.totalSteps() << "] > ";
    } else {
        cout << "  > ";
    }
    cout.flush();
}

void CLI::start() {
    showBanner();
    string line;
    while (true) {
        showPrompt();
        if (!getline(cin, line)) { cout << "\n  Bye!\n\n"; break; }
        auto cmd = CommandParser::parse(line);
        if (cmd.empty()) continue;
        if (cmd.name == "exit" || cmd.name == "quit" || cmd.name == "q") { cout << "\n  Bye!\n\n"; break; }
        cout << handle(cmd.name, cmd.args) << "\n";
    }
}

string CLI::handle(const string& cmd, const vector<string>& args) {
    if (cmd == "run") {
        if (args.empty()) return "  Usage: run <algorithm>   e.g.  run bubble";
        return ctrl.runAlgo(args[0]);
    }
    if (cmd == "next"  || cmd == "n")                   return ctrl.next();
    if (cmd == "prev"  || cmd == "p" || cmd == "back")  return ctrl.prev();
    if (cmd == "replay"|| cmd == "rewind")              return ctrl.rewind();
    if (cmd == "metrics"|| cmd == "m")                  return ctrl.metrics();

    if (cmd == "jump" || cmd == "j") {
        if (args.empty()) return "  Usage: jump <step number>   e.g.  jump 5";
        try { return ctrl.jump(stoi(args[0])); }
        catch (...) { return "  [!] '" + args[0] + "' is not a number."; }
    }
    if (cmd == "filter" || cmd == "f") {
        if (args.empty()) return "  Usage: filter <type>   e.g.  filter swap";
        return ctrl.filter(args[0]);
    }
    if (cmd == "compare" || cmd == "cmp") {
        if ((int)args.size() < 2) return "  Usage: compare <algo1> <algo2>   e.g.  compare bubble quick";
        return ctrl.compare(args[0], args[1]);
    }
    if (cmd == "list") {
        auto keys = ctrl.algoList();
        ostringstream out;
        out << "\n  Available algorithms:\n\n";
        for (auto& k : keys) out << "    run " << k << "\n";
        return out.str();
    }
    if (cmd == "clear" || cmd == "cls") {
        for (int i = 0; i < 40; i++) cout << "\n";
        return "";
    }
    if (cmd == "help" || cmd == "h" || cmd == "?") { showHelp(); return ""; }

    return "  Unknown command '" + cmd + "'. Type 'help'.";
}

void CLI::showHelp() const {
    cout << "\n";
    cout << "  +====================================================+\n";
    cout << "  |                    COMMANDS                        |\n";
    cout << "  +====================================================+\n";
    cout << "  SORTING\n";
    cout << "    run bubble     run insertion    run merge    run quick\n\n";
    cout << "  GRAPH\n";
    cout << "    run bfs        run dfs          run dijkstra\n\n";
    cout << "  TREE\n";
    cout << "    run inorder    run preorder     run postorder\n\n";
    cout << "  DATA STRUCTURES\n";
    cout << "    run stack      run queue        run pqueue\n\n";
    cout << "  REPLAY\n";
    cout << "    next (n)    prev (p)    jump <n>    rewind\n\n";
    cout << "  ANALYSIS\n";
    cout << "    metrics               - operation count + complexity\n";
    cout << "    filter <type>         - e.g.  filter swap\n";
    cout << "    compare <a> <b>       - e.g.  compare bubble merge\n\n";
    cout << "  Filter types: comparison swap assignment visit relax\n";
    cout << "                push pop enqueue dequeue pivot recurse tree done\n\n";
    cout << "  OTHER\n";
    cout << "    list    clear    help    exit\n";
    cout << "  +====================================================+\n\n";
}
