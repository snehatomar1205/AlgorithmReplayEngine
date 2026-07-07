#include "core/AlgorithmFactory.h"
#include "utils/InputHelper.h"
#include "algorithms/sorting/BubbleSort.h"
#include "algorithms/sorting/InsertionSort.h"
#include "algorithms/sorting/MergeSort.h"
#include "algorithms/sorting/QuickSort.h"
#include "algorithms/graph/BFS.h"
#include "algorithms/graph/DFS.h"
#include "algorithms/graph/Dijkstra.h"
#include "algorithms/tree/BinaryTreeTraversal.h"
#include "algorithms/ds/StackDemo.h"
#include "algorithms/ds/QueueDemo.h"
#include "algorithms/ds/PriorityQueueDemo.h"
#include <iostream>

static vector<int> defSort() { return {64, 34, 25, 12, 22, 11, 90}; }
static vector<int> defDS()   { return {5, 3, 8, 1, 9, 2, 7}; }

AlgorithmFactory::AlgorithmFactory() { setup(); }

void AlgorithmFactory::add(const string& key, MakeFn fn) {
    makers[key] = move(fn);
}

void AlgorithmFactory::setup() {
    add("bubble",    [] { return make_unique<BubbleSort>   (InputHelper::getArray("Bubble Sort — enter array:", defSort())); });
    add("insertion", [] { return make_unique<InsertionSort>(InputHelper::getArray("Insertion Sort — enter array:", defSort())); });
    add("merge",     [] { return make_unique<MergeSort>    (InputHelper::getArray("Merge Sort — enter array:", defSort())); });
    add("quick",     [] { return make_unique<QuickSort>    (InputHelper::getArray("Quick Sort — enter array:", defSort())); });

    add("bfs", [] {
        auto [g, s] = InputHelper::getGraph("BFS");
        return make_unique<BFS>(move(g), s);
    });
    add("dfs", [] {
        auto [g, s] = InputHelper::getGraph("DFS");
        return make_unique<DFS>(move(g), s);
    });
    add("dijkstra", [] {
        auto [g, s, n] = InputHelper::getWeightedGraph();
        return make_unique<Dijkstra>(move(g), s, n);
    });

    auto showTree = [] {
        cout << "\n  Demo BST:\n";
        cout << "       4\n      / \\\n     2   6\n    / \\ / \\\n   1  3 5  7\n\n";
    };
    add("inorder",   [showTree]{ showTree(); return make_unique<BinaryTreeTraversal>(BinaryTreeTraversal::Order::Inorder);   });
    add("preorder",  [showTree]{ showTree(); return make_unique<BinaryTreeTraversal>(BinaryTreeTraversal::Order::Preorder);  });
    add("postorder", [showTree]{ showTree(); return make_unique<BinaryTreeTraversal>(BinaryTreeTraversal::Order::Postorder); });

    add("stack",  [] { return make_unique<StackDemo>        (InputHelper::getArray("Stack — enter values to push:", defDS())); });
    add("queue",  [] { return make_unique<QueueDemo>        (InputHelper::getArray("Queue — enter values:", defDS())); });
    add("pqueue", [] { return make_unique<PriorityQueueDemo>(InputHelper::getArray("Priority Queue — enter values:", defDS())); });
}

unique_ptr<IAlgorithm> AlgorithmFactory::make(const string& key) const {
    auto it = makers.find(key);
    return it != makers.end() ? it->second() : nullptr;
}

bool AlgorithmFactory::knows(const string& key) const {
    return makers.count(key) > 0;
}

vector<string> AlgorithmFactory::keys() const {
    vector<string> res;
    for (auto& p : makers) res.push_back(p.first);
    return res;
}
