#include "core/MetricsEngine.h"
#include <sstream>
#include <cmath>

string MetricsEngine::fullReport(const EventRecorder& rec, const string& name, int inputSize) const {
    int cmps    = rec.count(EventType::Comparison);
    int swaps   = rec.count(EventType::Swap);
    int assigns = rec.count(EventType::Assignment);
    int visits  = rec.count(EventType::NodeVisit);
    int relax   = rec.count(EventType::EdgeRelaxation);
    int pushes  = rec.count(EventType::Push);
    int pops    = rec.count(EventType::Pop);
    int enqs    = rec.count(EventType::Enqueue);
    int deqs    = rec.count(EventType::Dequeue);
    int calls   = rec.count(EventType::RecursiveCall);
    int trees   = rec.count(EventType::TreeTraversal);

    ostringstream out;
    out << "\n  ╔══════════════════════════════════════╗\n";
    out << "  ║          METRICS REPORT              ║\n";
    out << "  ╚══════════════════════════════════════╝\n\n";
    out << "  Algorithm  : " << name      << "\n";
    out << "  Input size : " << inputSize << "\n";
    out << "  Total steps: " << rec.total() << "\n\n";
    out << "  --- Operations ---\n";
    if (cmps   > 0) out << "  Comparisons    : " << cmps   << "\n";
    if (swaps  > 0) out << "  Swaps          : " << swaps  << "\n";
    if (assigns> 0) out << "  Assignments    : " << assigns<< "\n";
    if (visits > 0) out << "  Nodes visited  : " << visits << "\n";
    if (relax  > 0) out << "  Edge relaxations: "<< relax  << "\n";
    if (pushes > 0) out << "  Pushes         : " << pushes << "\n";
    if (pops   > 0) out << "  Pops           : " << pops   << "\n";
    if (enqs   > 0) out << "  Enqueues       : " << enqs   << "\n";
    if (deqs   > 0) out << "  Dequeues       : " << deqs   << "\n";
    if (calls  > 0) out << "  Recursive calls: " << calls  << "\n";
    if (trees  > 0) out << "  Tree visits    : " << trees  << "\n";
    out << "\n  " << guessComplexity(cmps, inputSize) << "\n\n";
    return out.str();
}

string MetricsEngine::oneLiner(const EventRecorder& rec, const string& name) const {
    ostringstream out;
    out << "  " << name
        << "  |  comparisons: " << rec.count(EventType::Comparison)
        << "  |  swaps: "       << rec.count(EventType::Swap)
        << "  |  steps: "       << rec.total();
    return out.str();
}

string MetricsEngine::guessComplexity(int cmps, int n) const {
    if (n <= 1) return "Complexity: N/A";
    double dn = n;
    if (cmps <= dn + 5)            return "Complexity guess: O(n)";
    if (cmps <= dn * log2(dn) * 2) return "Complexity guess: O(n log n)";
    if (cmps <= dn * dn + dn)      return "Complexity guess: O(n^2)";
    return                                "Complexity guess: O(n^2) or worse";
}
