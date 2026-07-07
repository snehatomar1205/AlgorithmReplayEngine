# Algorithm Replay & Analysis Engine

A modular, event-driven C++17 console application that executes algorithms
while recording every internal operation — then lets you replay and analyze
each step interactively.

Think of it as a lightweight algorithm debugger and teaching tool.

---

## What It Does

- **Runs** 13 algorithms across sorting, graph, tree, and data structure categories
- **Records** every comparison, swap, node visit, recursion, etc. as a structured event
- **Replays** execution step-by-step — forward, backward, or jump to any step
- **Analyzes** operation counts and estimates time complexity
- **Compares** two algorithms side by side on the same input

---

## Algorithms Supported

| Category        | Algorithm            | Key          |
|----------------|----------------------|--------------|
| Sorting         | Bubble Sort          | `bubble`     |
| Sorting         | Insertion Sort       | `insertion`  |
| Sorting         | Merge Sort           | `merge`      |
| Sorting         | Quick Sort           | `quick`      |
| Graph           | Breadth-First Search | `bfs`        |
| Graph           | Depth-First Search   | `dfs`        |
| Graph           | Dijkstra's Algorithm | `dijkstra`   |
| Tree            | Inorder Traversal    | `inorder`    |
| Tree            | Preorder Traversal   | `preorder`   |
| Tree            | Postorder Traversal  | `postorder`  |
| Data Structures | Stack Demo           | `stack`      |
| Data Structures | Queue Demo           | `queue`      |
| Data Structures | Priority Queue Demo  | `pqueue`     |

---

## Build Instructions

### Option 1 — Single g++ Command

```bash
g++ -std=c++17 -Iinclude \
  src/core/EventRecorder.cpp \
  src/core/TimelineManager.cpp \
  src/core/MetricsEngine.cpp \
  src/core/AlgorithmFactory.cpp \
  src/core/ReplayController.cpp \
  src/algorithms/sorting/BubbleSort.cpp \
  src/algorithms/sorting/InsertionSort.cpp \
  src/algorithms/sorting/MergeSort.cpp \
  src/algorithms/sorting/QuickSort.cpp \
  src/algorithms/graph/BFS.cpp \
  src/algorithms/graph/DFS.cpp \
  src/algorithms/graph/Dijkstra.cpp \
  src/algorithms/tree/BinaryTreeTraversal.cpp \
  src/algorithms/ds/StackDemo.cpp \
  src/algorithms/ds/QueueDemo.cpp \
  src/algorithms/ds/PriorityQueueDemo.cpp \
  src/ui/CommandParser.cpp \
  src/ui/CLI.cpp \
  main.cpp \
  -o AlgorithmReplayEngine
```

### Option 2 — CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Requirements

- GCC 6.3+ (or any C++17-compatible compiler)
- No external libraries required — pure STL

---

## Usage

Run the binary:

```
./AlgorithmReplayEngine
```

### Sample Session

```
  > run bubble
  36 steps recorded.

  [bubble | step 1/36] > next
  ┌─ Step 2 / 36  [SWAP]
  │  Bubble Sort
  │  Swapping [0] and [1] → array: [34, 64, 25, 12, 22, 11, 90]
  │  State: [ 34, 64, 25, 12, 22, 11, 90 ]
  └──────────────────────────────────────

  [bubble | step 2/36] > jump 10
  [bubble | step 2/36] > metrics
  [bubble | step 2/36] > filter swap
  [bubble | step 2/36] > compare bubble merge
  [bubble | step 2/36] > exit
```

### All Commands

| Command            | What it does                              |
|--------------------|-------------------------------------------|
| `run <algo>`       | Execute an algorithm and record events    |
| `next` / `n`       | Step forward one event                    |
| `prev` / `p`       | Step backward one event                   |
| `jump <n>`         | Jump to step number n                     |
| `replay`           | Restart replay from step 1               |
| `metrics`          | Show operation count summary              |
| `filter <type>`    | Show only events of a given type          |
| `compare <a> <b>`  | Compare two algorithms on same input      |
| `list`             | Show all available algorithm names        |
| `help`             | Show help menu                            |
| `clear`            | Clear screen                              |
| `exit`             | Quit                                      |

### Filter Types

`comparison` `swap` `assignment` `visit` `relax` `push` `pop` `enqueue` `dequeue` `pivot` `recurse` `tree` `completion`

---

## Architecture

```
CLI  →  CommandParser
  ↓
ReplayController
  ├── AlgorithmFactory   (Strategy + Factory pattern)
  ├── EventRecorder      (Observer pattern — receives events)
  ├── TimelineManager    (navigation through recorded events)
  └── MetricsEngine      (counts and reports operation statistics)
        ↓
  IAlgorithm (Strategy interface)
  BubbleSort | MergeSort | BFS | DFS | Dijkstra | ...
```

### Design Patterns Used

| Pattern   | Where                          | Why                                          |
|-----------|-------------------------------|----------------------------------------------|
| Strategy  | `IAlgorithm`                  | All algorithms are interchangeable           |
| Observer  | `EventRecorder` + callbacks   | Algorithms emit events without knowing who listens |
| Factory   | `AlgorithmFactory`            | Add algorithms without changing existing code |

---

## Folder Structure

```
AlgorithmReplayEngine/
├── main.cpp                      Entry point (minimal)
├── CMakeLists.txt
├── README.md
├── include/
│   ├── core/
│   │   ├── Event.h               Event struct + EventType enum
│   │   ├── IAlgorithm.h          Strategy interface
│   │   ├── EventRecorder.h       Collects events during execution
│   │   ├── TimelineManager.h     Navigation through recorded events
│   │   ├── MetricsEngine.h       Counts and reports statistics
│   │   ├── ReplayController.h    Orchestrator — wires everything
│   │   └── AlgorithmFactory.h    Creates algorithms by name
│   ├── algorithms/
│   │   ├── sorting/              BubbleSort InsertionSort MergeSort QuickSort
│   │   ├── graph/                BFS DFS Dijkstra
│   │   ├── tree/                 BinaryTreeTraversal
│   │   └── ds/                   StackDemo QueueDemo PriorityQueueDemo
│   └── ui/
│       ├── CLI.h                 Interactive shell
│       └── CommandParser.h       Tokenises user input
└── src/                          Matching .cpp implementations
```

---

## Software Engineering Principles Applied

- **SOLID** — Single responsibility per class; open for extension (add algorithm = add file)
- **Strategy Pattern** — `IAlgorithm` makes all algorithms interchangeable
- **Observer Pattern** — Algorithms never talk to the recorder directly
- **Factory Pattern** — `AlgorithmFactory` maps names to constructors
- **RAII** — All memory managed via `std::unique_ptr` and value types
- **Const correctness** — `const` used throughout on methods and references
- **DRY** — `makeEvent()` helper in each algorithm avoids repeated boilerplate
- **Separation of Concerns** — CLI knows nothing about events; algorithms know nothing about replay

---

## Future Improvements

- Load custom input arrays from command line or file
- Export execution trace to JSON or CSV
- Add more algorithms
- Color-coded terminal output (with ANSI guard for Windows)
- Unit test suite with recorded golden outputs
- Interactive graph builder (user defines nodes and edges)

---

