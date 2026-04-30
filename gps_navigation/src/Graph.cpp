#include "Graph.hpp"
#include <stdexcept>

int Graph::addNode(float x, float y) {
    int id = (int)_nodes.size();
    _nodes.push_back({id, x, y});
    _adj.emplace_back();
    return id;
}

void Graph::addEdge(int a, int b, float weight) {
    if (a < 0 || b < 0 || a >= (int)_nodes.size() || b >= (int)_nodes.size()) throw std::out_of_range("node");
    _adj[a].push_back({b, weight, weight, false});
    _adj[b].push_back({a, weight, weight, false});
}

const std::vector<Edge>& Graph::neighbors(int node) const { return _adj[node]; }
std::vector<Edge>& Graph::neighbors(int node) { return _adj[node]; }

void Graph::setEdgeWeight(int u, int v, float w) {
    for (auto &e : _adj[u]) if (e.to == v) e.weight = w;
    for (auto &e : _adj[v]) if (e.to == u) e.weight = w;
}

void Graph::setEdgeBlocked(int u, int v, bool blocked) {
    for (auto &e : _adj[u]) if (e.to == v) e.blocked = blocked;
    for (auto &e : _adj[v]) if (e.to == u) e.blocked = blocked;
}
