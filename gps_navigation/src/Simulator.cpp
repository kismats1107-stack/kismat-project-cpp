#include "Simulator.hpp"
#include <chrono>

TrafficSimulator::TrafficSimulator(Graph& g): graph(g) {
    std::random_device rd; rng.seed(rd());
}

void TrafficSimulator::update(float dt){
    if (!enabled) return;
    timer += dt;
    if (timer < 1.0f) return;
    timer = 0.f;
    // randomly pick some edges to congest or clear
    std::uniform_real_distribution<float> p(0,1);
    int n = (int)graph.nodes().size();
    for (int u=0; u<n; ++u){
        for (auto &e : graph.neighbors(u)){
            if (u < e.to) { // only handle each undirected edge once
                float r = p(rng);
                if (r < 0.08f) {
                    // heavy congestion
                    graph.setEdgeWeight(u, e.to, e.baseWeight * 5.f);
                } else if (r < 0.15f) {
                    // block road
                    graph.setEdgeBlocked(u, e.to, true);
                } else if (r < 0.5f) {
                    // slight slow
                    graph.setEdgeWeight(u, e.to, e.baseWeight * (1.f + p(rng)*1.0f));
                    graph.setEdgeBlocked(u, e.to, false);
                } else {
                    // clear
                    graph.setEdgeWeight(u, e.to, e.baseWeight);
                    graph.setEdgeBlocked(u, e.to, false);
                }
            }
        }
    }
}

void TrafficSimulator::randomizeOnce(){
    enabled = false; update(1.1f);
}

void TrafficSimulator::reset(){
    int n = (int)graph.nodes().size();
    for (int u=0; u<n; ++u) for (auto &e : graph.neighbors(u)) graph.setEdgeBlocked(u, e.to, false), graph.setEdgeWeight(u, e.to, e.baseWeight);
}
