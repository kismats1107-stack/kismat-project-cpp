#pragma once
#include <vector>
#include <cmath>

struct Edge {
    int to;
    float baseWeight; // base distance/time
    float weight; // current weight (affected by traffic)
    bool blocked = false;
};

struct Node {
    int id;
    float x, y;
};

class Graph {
public:
    Graph() = default;
    int addNode(float x, float y);
    void addEdge(int a, int b, float weight);
    const std::vector<Edge>& neighbors(int node) const;
    std::vector<Edge>& neighbors(int node);
    const std::vector<Node>& nodes() const { return _nodes; }
    void setEdgeWeight(int u, int v, float w);
    void setEdgeBlocked(int u, int v, bool blocked);
private:
    std::vector<Node> _nodes;
    std::vector<std::vector<Edge>> _adj;
};

inline float euclidean(const Node& a, const Node& b) {
    float dx = a.x - b.x; float dy = a.y - b.y; return std::sqrt(dx*dx + dy*dy);
}
