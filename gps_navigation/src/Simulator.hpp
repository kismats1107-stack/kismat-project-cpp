#pragma once
#include "Graph.hpp"
#include <random>

class TrafficSimulator {
public:
    TrafficSimulator(Graph& g);
    void update(float dt);
    void randomizeOnce();
    void reset();
    void setEnabled(bool e) { enabled = e; }
    bool isEnabled() const { return enabled; }
private:
    Graph& graph;
    std::mt19937 rng;
    bool enabled = false;
    float timer = 0.f;
};
