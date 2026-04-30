#include "Pathfinding.hpp"
#include <queue>
#include <limits>
#include <cmath>

static std::vector<int> reconstruct(int target, const std::vector<int>& parent) {
    std::vector<int> path;
    if (parent[target] == -1) return path;
    for (int at = target; at != -1; at = parent[at]) path.push_back(at);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<int> dijkstra(const Graph& g, int source, int target) {
    int n = (int)g.nodes().size();
    const float INF = std::numeric_limits<float>::infinity();
    std::vector<float> dist(n, INF);
    std::vector<int> parent(n, -1);
    using P = std::pair<float,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    dist[source]=0; pq.push({0,source});
    while(!pq.empty()){
        auto [d,u]=pq.top(); pq.pop();
        if (d!=dist[u]) continue;
        if (u==target) break;
        for (auto &e : g.neighbors(u)){
            if (e.blocked) continue;
            float nd = d + e.weight;
            if (nd < dist[e.to]){ dist[e.to]=nd; parent[e.to]=u; pq.push({nd,e.to}); }
        }
    }
    return reconstruct(target, parent);
}

std::vector<int> astar(const Graph& g, int source, int target) {
    int n = (int)g.nodes().size();
    const float INF = std::numeric_limits<float>::infinity();
    std::vector<float> gscore(n, INF), fscore(n, INF);
    std::vector<int> parent(n, -1);
    auto &nodes = g.nodes();
    auto heuristic = [&](int a, int b){ return euclidean(nodes[a], nodes[b]); };
    using P = std::pair<float,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> open;
    gscore[source]=0; fscore[source]=heuristic(source,target);
    open.push({fscore[source], source});
    while(!open.empty()){
        auto [f,u]=open.top(); open.pop();
        if (u==target) return reconstruct(target, parent);
        for (auto &e: g.neighbors(u)){
            if (e.blocked) continue;
            float tentative = gscore[u] + e.weight;
            if (tentative < gscore[e.to]){
                parent[e.to]=u; gscore[e.to]=tentative; fscore[e.to]=tentative+heuristic(e.to,target);
                open.push({fscore[e.to], e.to});
            }
        }
    }
    return {};
}
