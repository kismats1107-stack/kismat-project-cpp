#include "MapLoader.hpp"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <iostream>

bool loadMapFromCSV(Graph& g, const std::string& nodesFile, const std::string& edgesFile){
    std::ifstream nf(nodesFile);
    if (!nf.is_open()) return false;
    std::unordered_map<long long,int> idMap;
    std::string line;
    while (std::getline(nf, line)){
        if (line.empty()) continue;
        std::istringstream ss(line);
        long long id; float x,y;
        if (!(ss >> id)) continue;
        char c; // skip separator
        if (ss.peek()==',') ss.get(c);
        if (!(ss >> x)) continue; if (ss.peek()==',') ss.get(c); if (!(ss>>y)) continue;
        int nid = g.addNode(x,y);
        idMap[id]=nid;
    }
    nf.close();

    std::ifstream ef(edgesFile);
    if (!ef.is_open()) return false;
    while (std::getline(ef, line)){
        if (line.empty()) continue;
        std::istringstream ss(line);
        long long a,b; float w=0.f; char comma;
        if (!(ss>>a)) continue; if (ss.peek()==',') ss.get(comma);
        if (!(ss>>b)) continue; if (ss.peek()==',') ss.get(comma);
        if (!(ss>>w)) w = 0.f;
        auto ita = idMap.find(a); auto itb = idMap.find(b);
        if (ita==idMap.end() || itb==idMap.end()) continue;
        float weight = w>0.f ? w : euclidean(g.nodes()[ita->second], g.nodes()[itb->second]);
        g.addEdge(ita->second, itb->second, weight);
    }
    ef.close();
    return true;
}
