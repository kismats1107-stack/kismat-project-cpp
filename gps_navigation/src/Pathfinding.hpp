#pragma once
#include "Graph.hpp"
#include <vector>

// Return path as list of node ids from source to target (inclusive). Empty if none.
std::vector<int> dijkstra(const Graph& g, int source, int target);
std::vector<int> astar(const Graph& g, int source, int target);
