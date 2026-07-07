#include "core/ReplayController.h"
#include <sstream>

static EventType strToType(const string& s, bool& ok) {
    ok = true;
    if (s == "comparison" || s == "compare") return EventType::Comparison;
    if (s == "swap")        return EventType::Swap;
    if (s == "assignment")  return EventType::Assignment;
    if (s == "visit")       return EventType::NodeVisit;
    if (s == "relax")       return EventType::EdgeRelaxation;
    if (s == "push")        return EventType::Push;
    if (s == "pop")         return EventType::Pop;
    if (s == "enqueue")     return EventType::Enqueue;
    if (s == "dequeue")     return EventType::Dequeue;
    if (s == "pivot")       return EventType::PivotSelection;
    if (s == "recurse" || s == "call") return EventType::RecursiveCall;
    if (s == "tree")        return EventType::TreeTraversal;
    if (s == "done")        return EventType::Completion;
    ok = false;
    return EventType::Completion;
}

ReplayController::ReplayController() : lastSize(0) {}

string ReplayController::runAlgo(const string& key) {
    if (!factory.knows(key))
        return "  [!] Don't know '" + key + "'. Type 'help' to see what's available.";

    recorder.clear();
    timeline.clear();

    auto algo = factory.make(key);
    lastName  = algo->name();
    lastKey   = key;
    lastSize  = 7;

    algo->run(recorder.emitter());

    if (!recorder.all().empty() && !recorder.all()[0].data.empty())
        lastSize = (int)recorder.all()[0].data.size();

    timeline.load(recorder.all());

    ostringstream out;
    out << "\n  Ran: " << lastName << "\n";
    out << "  " << timeline.size() << " steps recorded.\n";
    out << "  Use 'next' to step through. Type 'metrics' to see stats.\n";
    return out.str();
}

string ReplayController::arrayStr(const vector<int>& arr) const {
    ostringstream out;
    out << "[ ";
    for (int i = 0; i < (int)arr.size(); i++) {
        out << (arr[i] == -1 ? "INF" : to_string(arr[i]));
        if (i < (int)arr.size()-1) out << ", ";
    }
    out << " ]";
    return out.str();
}

string ReplayController::showEvent(const Event& e) const {
    ostringstream out;
    out << "\n  +----- Step " << e.stepNumber << " / " << timeline.size()
        << "  [" << typeToStr(e.type) << "] -----\n";
    out << "  | " << e.algoName << "\n";
    out << "  | " << e.message  << "\n";
    if (!e.data.empty())
        out << "  | state: " << arrayStr(e.data) << "\n";
    for (auto& kv : e.info)
        out << "  |  " << kv.first << " = " << kv.second << "\n";
    out << "  +------------------------------------------\n";
    if (!timeline.atStart()) out << "  [prev] ";
    if (!timeline.atEnd())   out << "[next] ";
    out << "[jump N] [metrics]\n";
    return out.str();
}

string ReplayController::next() {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    if (timeline.atEnd())      return "  [!] Already at last step. Type 'rewind' to go back.";
    timeline.forward();
    auto e = timeline.current();
    return e ? showEvent(*e) : "";
}

string ReplayController::prev() {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    if (timeline.atStart())    return "  [!] Already at step 1.";
    timeline.backward();
    auto e = timeline.current();
    return e ? showEvent(*e) : "";
}

string ReplayController::jump(int step) {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    if (!timeline.goTo(step))
        return "  [!] Step " + to_string(step) + " doesn't exist. Range is 1 to " + to_string(timeline.size()) + ".";
    auto e = timeline.current();
    return e ? showEvent(*e) : "";
}

string ReplayController::rewind() {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    timeline.rewind();
    auto e = timeline.current();
    return "  Back to step 1.\n" + (e ? showEvent(*e) : "");
}

string ReplayController::metrics() const {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    return metrics_.fullReport(recorder, lastName, lastSize);
}

string ReplayController::filter(const string& typeName) const {
    if (!timeline.hasEvents()) return "  [!] Run an algorithm first.";
    bool ok;
    EventType t = strToType(typeName, ok);
    if (!ok) return "  [!] Unknown type '" + typeName + "'.\n  Try: comparison swap assignment visit relax push pop enqueue dequeue pivot recurse tree done";

    auto res = timeline.filterBy(t);
    if (res.empty()) return "  No '" + typeName + "' events found.";

    ostringstream out;
    out << "\n  " << res.size() << " [" << typeToStr(t) << "] events:\n\n";
    for (auto* e : res)
        out << "  step " << e->stepNumber << ": " << e->message << "\n";
    return out.str();
}

string ReplayController::compare(const string& a, const string& b) {
    if (!factory.knows(a)) return "  [!] Unknown algo: " + a;
    if (!factory.knows(b)) return "  [!] Unknown algo: " + b;

    EventRecorder rA, rB;
    auto algoA = factory.make(a);
    auto algoB = factory.make(b);
    algoA->run(rA.emitter());
    algoB->run(rB.emitter());

    int cA = rA.count(EventType::Comparison);
    int cB = rB.count(EventType::Comparison);

    ostringstream out;
    out << "\n  === COMPARISON ===\n\n";
    out << metrics_.oneLiner(rA, algoA->name()) << "\n";
    out << metrics_.oneLiner(rB, algoB->name()) << "\n\n";
    if      (cA < cB) out << "  Winner: " << algoA->name() << " (" << cA << " vs " << cB << " comparisons)\n";
    else if (cB < cA) out << "  Winner: " << algoB->name() << " (" << cB << " vs " << cA << " comparisons)\n";
    else              out << "  Tied at " << cA << " comparisons each\n";
    return out.str();
}

bool   ReplayController::ready()      const { return timeline.hasEvents(); }
int    ReplayController::curStep()    const { return timeline.pos(); }
int    ReplayController::totalSteps() const { return timeline.size(); }
string ReplayController::algoName()   const { return lastName; }
string ReplayController::algoKey()    const { return lastKey; }
vector<string> ReplayController::algoList() const { return factory.keys(); }
