#pragma once
#include "Graph.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>

struct NavigationStats {
    int source = -1;
    int destination = -1;
    double routeDistance = 0.0;
    double routeTravelTime = 0.0;
    double algorithmTimeMs = 0.0;
    int blockedRoads = 0;
    std::string algorithmName = "-";
    std::size_t pathNodes = 0;
};

enum class ButtonAction {
    None,
    Dijkstra,
    AStar,
    ToggleTraffic,
    Reset,
    Compare
};

class MapRenderer {
public:
    MapRenderer(const Graph& g, sf::RenderWindow& win);
    // draw path and route summary panel
    void draw(const std::vector<int>& path, const NavigationStats& stats = {});
    ButtonAction hitTestButton(sf::Vector2f point) const;
    bool hasFont() const { return fontLoaded; }
private:
    const Graph& graph;
    sf::RenderWindow& window;
    sf::Font font;
    bool fontLoaded = false;
    struct ButtonSpec {
        sf::FloatRect bounds;
        const char* label;
        ButtonAction action;
    };
    static constexpr std::size_t buttonCount = 5;
    std::array<ButtonSpec, buttonCount> buttons{};
    void drawBitmapText(const std::string& text, sf::Vector2f position, float scale, sf::Color color);
    void drawBitmapGlyph(char c, sf::Vector2f position, float scale, sf::Color color);
};
