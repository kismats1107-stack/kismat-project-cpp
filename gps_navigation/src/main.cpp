#include <SFML/Graphics.hpp>
#include "Graph.hpp"
#include "Pathfinding.hpp"
#include "Simulator.hpp"
#include "MapRenderer.hpp"
#include <iostream>
#include <chrono>
#include <filesystem>

int main(){
    const int width = 1000, height = 700;
    sf::RenderWindow window(sf::VideoMode(width, height), "GPS Navigation Simulator");

    Graph g;
    // Try to load sample CSV map if present, otherwise fall back to grid city
    bool loaded = false;
    try {
        if (std::filesystem::exists("data/sample_map/nodes.csv") && std::filesystem::exists("data/sample_map/edges.csv")){
            loaded = loadMapFromCSV(g, "data/sample_map/nodes.csv", "data/sample_map/edges.csv");
            if (!loaded) std::cout<<"Failed to load CSV map, falling back to grid.\n";
        }
    } catch (...) { }
    if (!loaded) {
        const int cols = 10, rows = 7; const float sx = 80.f, sy = 80.f; const float margin = 60.f;
        for (int y=0;y<rows;++y) for (int x=0;x<cols;++x) g.addNode(margin + x*sx, margin + y*sy);
        auto id = [&](int x,int y){ return y*cols + x; };
        for (int y=0;y<rows;++y) for (int x=0;x<cols;++x){
            if (x+1<cols) g.addEdge(id(x,y), id(x+1,y), euclidean(g.nodes()[id(x,y)], g.nodes()[id(x+1,y)]));
            if (y+1<rows) g.addEdge(id(x,y), id(x,y+1), euclidean(g.nodes()[id(x,y)], g.nodes()[id(x,y+1)]));
        }
    }

    MapRenderer renderer(g, window);
    TrafficSimulator sim(g);

    int src=-1, dst=-1;
    std::vector<int> curPath;
    bool autoSim=false;
    sf::Clock clock;
    NavigationStats navStats;
    double lastTimeMs = 0.0;
    std::string lastAlgo = "-";

    auto countBlockedRoads = [&]() {
        int count = 0;
        const auto& nodes = g.nodes();
        for (std::size_t u = 0; u < nodes.size(); ++u) {
            for (const auto& e : g.neighbors(static_cast<int>(u))) {
                if (static_cast<int>(u) < e.to && e.blocked) {
                    ++count;
                }
            }
        }
        return count;
    };

    auto pathDistance = [&](const std::vector<int>& path) {
        double total = 0.0;
        for (std::size_t i = 1; i < path.size(); ++i) {
            int u = path[i - 1];
            int v = path[i];
            for (const auto& e : g.neighbors(u)) {
                if (e.to == v) {
                    total += e.weight;
                    break;
                }
            }
        }
        return total;
    };

    while(window.isOpen()){
        float dt = clock.restart().asSeconds();
        sf::Event ev;
        while(window.pollEvent(ev)){
            if(ev.type==sf::Event::Closed) window.close();
            if(ev.type==sf::Event::MouseButtonPressed && ev.mouseButton.button==sf::Mouse::Left){
                sf::Vector2i m(ev.mouseButton.x, ev.mouseButton.y);
                ButtonAction action = renderer.hitTestButton(sf::Vector2f(static_cast<float>(m.x), static_cast<float>(m.y)));
                if (action != ButtonAction::None) {
                    if (action == ButtonAction::ToggleTraffic) {
                        autoSim = !autoSim;
                        sim.setEnabled(autoSim);
                    } else if (action == ButtonAction::Reset) {
                        sim.reset();
                        curPath.clear();
                    } else if (action == ButtonAction::Dijkstra && src >= 0 && dst >= 0) {
                        auto t0 = std::chrono::high_resolution_clock::now();
                        auto p = dijkstra(g, src, dst);
                        auto t1 = std::chrono::high_resolution_clock::now();
                        lastTimeMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
                        lastAlgo = "Dijkstra";
                        curPath = p;
                    } else if (action == ButtonAction::AStar && src >= 0 && dst >= 0) {
                        auto t0 = std::chrono::high_resolution_clock::now();
                        auto p = astar(g, src, dst);
                        auto t1 = std::chrono::high_resolution_clock::now();
                        lastTimeMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
                        lastAlgo = "A*";
                        curPath = p;
                    } else if (action == ButtonAction::Compare && src >= 0 && dst >= 0) {
                        auto t0 = std::chrono::high_resolution_clock::now();
                        auto p1 = dijkstra(g, src, dst);
                        auto t1 = std::chrono::high_resolution_clock::now();
                        auto t2 = std::chrono::high_resolution_clock::now();
                        auto p2 = astar(g, src, dst);
                        auto t3 = std::chrono::high_resolution_clock::now();
                        double tD = std::chrono::duration<double, std::milli>(t1 - t0).count();
                        double tA = std::chrono::duration<double, std::milli>(t3 - t2).count();
                        std::cout << "Dijkstra nodes: " << p1.size() << " time=" << tD << "ms  A*: " << p2.size() << " time=" << tA << "ms\n";
                        lastAlgo = "Compare";
                        lastTimeMs = tA;
                        curPath = p2;
                    }
                    continue;
                }

                // choose nearest node
                int best=-1; float bestd=1e9f;
                for (auto &n : g.nodes()){
                    float dx = n.x - m.x, dy = n.y - m.y; float d = dx*dx+dy*dy;
                    if (d < bestd){ bestd=d; best=n.id; }
                }
                if (src==-1) src=best; else if (dst==-1) dst=best; else { src=best; dst=-1; curPath.clear(); }
            }
            if(ev.type==sf::Event::KeyPressed){
                if(ev.key.code==sf::Keyboard::D && src>=0 && dst>=0){
                    auto t0 = std::chrono::high_resolution_clock::now();
                    auto p = dijkstra(g, src, dst);
                    auto t1 = std::chrono::high_resolution_clock::now();
                    lastTimeMs = std::chrono::duration<double, std::milli>(t1-t0).count();
                    lastAlgo = "Dijkstra"; curPath = p;
                    std::cout<<"Dijkstra path size="<<curPath.size()<<" time="<<lastTimeMs<<"ms\n";
                }
                if(ev.key.code==sf::Keyboard::A && src>=0 && dst>=0){
                    auto t0 = std::chrono::high_resolution_clock::now();
                    auto p = astar(g, src, dst);
                    auto t1 = std::chrono::high_resolution_clock::now();
                    lastTimeMs = std::chrono::duration<double, std::milli>(t1-t0).count();
                    lastAlgo = "A*"; curPath = p;
                    std::cout<<"A* path size="<<curPath.size()<<" time="<<lastTimeMs<<"ms\n";
                }
                if(ev.key.code==sf::Keyboard::T){ autoSim = !autoSim; sim.setEnabled(autoSim); }
                if(ev.key.code==sf::Keyboard::R){ sim.reset(); curPath.clear(); }
                if(ev.key.code==sf::Keyboard::Space && src>=0 && dst>=0){ // compare both
                    auto t0 = std::chrono::high_resolution_clock::now(); auto p1 = dijkstra(g, src, dst); auto t1 = std::chrono::high_resolution_clock::now();
                    auto t2 = std::chrono::high_resolution_clock::now(); auto p2 = astar(g, src, dst); auto t3 = std::chrono::high_resolution_clock::now();
                    double tD = std::chrono::duration<double, std::milli>(t1-t0).count();
                    double tA = std::chrono::duration<double, std::milli>(t3-t2).count();
                    std::cout<<"Dijkstra nodes: "<<p1.size()<<" time="<<tD<<"ms  A*: "<<p2.size()<<" time="<<tA<<"ms\n";
                    lastAlgo = "Compare"; lastTimeMs = tA; curPath = p2;
                }
            }
        }

        sim.update(dt);

        // dynamic reroute: if autoSim and path exists, recompute periodically and measure
        if (autoSim && src>=0 && dst>=0){
            auto t0 = std::chrono::high_resolution_clock::now();
            curPath = astar(g, src, dst);
            auto t1 = std::chrono::high_resolution_clock::now();
            lastTimeMs = std::chrono::duration<double, std::milli>(t1-t0).count();
            lastAlgo = "A* (auto)";
        }

        navStats.source = src;
        navStats.destination = dst;
        navStats.algorithmName = lastAlgo;
        navStats.algorithmTimeMs = lastTimeMs;
        navStats.pathNodes = curPath.size();
        navStats.blockedRoads = countBlockedRoads();
        navStats.routeDistance = curPath.empty() ? 0.0 : pathDistance(curPath);
        navStats.routeTravelTime = navStats.routeDistance;

        window.clear(sf::Color(240,240,240));
        renderer.draw(curPath, navStats);
        window.display();
    }
    return 0;
}
