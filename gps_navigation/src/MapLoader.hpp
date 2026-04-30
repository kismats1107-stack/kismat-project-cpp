#pragma once
#include "Graph.hpp"
#include <string>

// Load nodes and edges from CSV files into the provided Graph.
// nodes.csv format: id,x,y
// edges.csv format: id_from,id_to[,weight]
bool loadMapFromCSV(Graph& g, const std::string& nodesFile, const std::string& edgesFile);
