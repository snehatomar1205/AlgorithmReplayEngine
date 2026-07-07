#!/bin/bash
echo "[BUILD] Compiling AlgorithmReplayEngine (C++17)..."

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
  src/utils/InputHelper.cpp \
  src/ui/CommandParser.cpp \
  src/ui/CLI.cpp \
  main.cpp \
  -o AlgorithmReplayEngine

echo "[BUILD] Done! Run with: ./AlgorithmReplayEngine"
