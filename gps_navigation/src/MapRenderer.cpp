#include "MapRenderer.hpp"
#include <array>
#include <cctype>

namespace {
struct Glyph {
    char c;
    std::array<const char*, 7> rows;
};

const Glyph glyphs[] = {
    {'A', {" XXX ", "X   X", "X   X", "XXXXX", "X   X", "X   X", "X   X"}},
    {'B', {"XXXX ", "X   X", "X   X", "XXXX ", "X   X", "X   X", "XXXX "}},
    {'C', {" XXX ", "X   X", "X    ", "X    ", "X    ", "X   X", " XXX "}},
    {'D', {"XXXX ", "X   X", "X   X", "X   X", "X   X", "X   X", "XXXX "}},
    {'E', {"XXXXX", "X    ", "X    ", "XXXX ", "X    ", "X    ", "XXXXX"}},
    {'F', {"XXXXX", "X    ", "X    ", "XXXX ", "X    ", "X    ", "X    "}},
    {'G', {" XXX ", "X   X", "X    ", "X XXX", "X   X", "X   X", " XXX "}},
    {'H', {"X   X", "X   X", "X   X", "XXXXX", "X   X", "X   X", "X   X"}},
    {'I', {" XXX ", "  X  ", "  X  ", "  X  ", "  X  ", "  X  ", " XXX "}},
    {'J', {"  XXX", "   X ", "   X ", "   X ", "   X ", "X  X ", " XX  "}},
    {'K', {"X   X", "X  X ", "X X  ", "XX   ", "X X  ", "X  X ", "X   X"}},
    {'L', {"X    ", "X    ", "X    ", "X    ", "X    ", "X    ", "XXXXX"}},
    {'M', {"X   X", "XX XX", "X X X", "X   X", "X   X", "X   X", "X   X"}},
    {'N', {"X   X", "XX  X", "X X X", "X  XX", "X   X", "X   X", "X   X"}},
    {'O', {" XXX ", "X   X", "X   X", "X   X", "X   X", "X   X", " XXX "}},
    {'P', {"XXXX ", "X   X", "X   X", "XXXX ", "X    ", "X    ", "X    "}},
    {'Q', {" XXX ", "X   X", "X   X", "X   X", "X X X", "X  X ", " XX X"}},
    {'R', {"XXXX ", "X   X", "X   X", "XXXX ", "X X  ", "X  X ", "X   X"}},
    {'S', {" XXXX", "X    ", "X    ", " XXX ", "    X", "    X", "XXXX "}},
    {'T', {"XXXXX", "  X  ", "  X  ", "  X  ", "  X  ", "  X  ", "  X  "}},
    {'U', {"X   X", "X   X", "X   X", "X   X", "X   X", "X   X", " XXX "}},
    {'V', {"X   X", "X   X", "X   X", "X   X", "X   X", " X X ", "  X  "}},
    {'W', {"X   X", "X   X", "X   X", "X X X", "X X X", "XX XX", "X   X"}},
    {'X', {"X   X", "X   X", " X X ", "  X  ", " X X ", "X   X", "X   X"}},
    {'Y', {"X   X", "X   X", " X X ", "  X  ", "  X  ", "  X  ", "  X  "}},
    {'Z', {"XXXXX", "    X", "   X ", "  X  ", " X   ", "X    ", "XXXXX"}},
    {'0', {" XXX ", "X  XX", "X X X", "X X X", "XX  X", "X   X", " XXX "}},
    {'1', {"  X  ", " XX  ", "X X  ", "  X  ", "  X  ", "  X  ", "XXXXX"}},
    {'2', {" XXX ", "X   X", "    X", "   X ", "  X  ", " X   ", "XXXXX"}},
    {'3', {" XXX ", "X   X", "    X", "  XX ", "    X", "X   X", " XXX "}},
    {'4', {"   X ", "  XX ", " X X ", "X  X ", "XXXXX", "   X ", "   X "}},
    {'5', {"XXXXX", "X    ", "X    ", "XXXX ", "    X", "X   X", " XXX "}},
    {'6', {" XXX ", "X    ", "X    ", "XXXX ", "X   X", "X   X", " XXX "}},
    {'7', {"XXXXX", "    X", "   X ", "  X  ", " X   ", " X   ", " X   "}},
    {'8', {" XXX ", "X   X", "X   X", " XXX ", "X   X", "X   X", " XXX "}},
    {'9', {" XXX ", "X   X", "X   X", " XXXX", "    X", "    X", " XXX "}},
    {':', {"     ", "  X  ", "     ", "     ", "  X  ", "     ", "     "}},
    {'*', {"     ", "X X X", " XXX ", "XXXXX", " XXX ", "X X X", "     "}},
    {'-', {"     ", "     ", "     ", " XXX ", "     ", "     ", "     "}},
    {'.', {"     ", "     ", "     ", "     ", "     ", "  X  ", "     "}},
    {'/', {"    X", "   X ", "   X ", "  X  ", " X   ", " X   ", "X    "}},
    {'(', {"   X ", "  X  ", " X   ", " X   ", " X   ", "  X  ", "   X "}},
    {')', {" X   ", "  X  ", "   X ", "   X ", "   X ", "  X  ", " X   "}},
    {' ', {"     ", "     ", "     ", "     ", "     ", "     ", "     "}},
};

const Glyph* lookupGlyph(char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    for (const auto& glyph : glyphs) {
        if (glyph.c == c) return &glyph;
    }
    return nullptr;
}
}

MapRenderer::MapRenderer(const Graph& g, sf::RenderWindow& win): graph(g), window(win) {
    // try to load font from assets; not fatal if missing
    if (font.loadFromFile("assets/DejaVuSans.ttf") || font.loadFromFile("assets/font.ttf")) {
        fontLoaded = true;
    } else {
        fontLoaded = false;
    }

    buttons = {
        ButtonSpec{sf::FloatRect(720.f, 20.f, 240.f, 34.f), "DIJKSTRA", ButtonAction::Dijkstra},
        ButtonSpec{sf::FloatRect(720.f, 62.f, 240.f, 34.f), "A STAR", ButtonAction::AStar},
        ButtonSpec{sf::FloatRect(720.f, 104.f, 240.f, 34.f), "TOGGLE TRAFFIC", ButtonAction::ToggleTraffic},
        ButtonSpec{sf::FloatRect(720.f, 146.f, 240.f, 34.f), "RESET", ButtonAction::Reset},
        ButtonSpec{sf::FloatRect(720.f, 188.f, 240.f, 34.f), "COMPARE", ButtonAction::Compare},
    };
}

ButtonAction MapRenderer::hitTestButton(sf::Vector2f point) const {
    for (const auto& button : buttons) {
        if (button.bounds.contains(point)) {
            return button.action;
        }
    }
    return ButtonAction::None;
}

void MapRenderer::drawBitmapGlyph(char c, sf::Vector2f position, float scale, sf::Color color) {
    const Glyph* glyph = lookupGlyph(c);
    if (!glyph) return;
    sf::RectangleShape pixel(sf::Vector2f(scale, scale));
    pixel.setFillColor(color);
    for (std::size_t row = 0; row < glyph->rows.size(); ++row) {
        const char* line = glyph->rows[row];
        for (std::size_t col = 0; line[col] != '\0'; ++col) {
            if (line[col] == 'X') {
                pixel.setPosition(position.x + static_cast<float>(col) * scale, position.y + static_cast<float>(row) * scale);
                window.draw(pixel);
            }
        }
    }
}

void MapRenderer::drawBitmapText(const std::string& text, sf::Vector2f position, float scale, sf::Color color) {
    float cursorX = position.x;
    for (char c : text) {
        if (c == '\n') {
            position.y += scale * 8.f;
            cursorX = position.x;
            continue;
        }
        drawBitmapGlyph(c, {cursorX, position.y}, scale, color);
        cursorX += scale * 6.f;
    }
}

void MapRenderer::draw(const std::vector<int>& path, const NavigationStats& stats){
    // draw edges
    sf::VertexArray lines(sf::Lines);
    for (auto &u : graph.nodes()){
        for (auto &e : graph.neighbors(u.id)){
            if (u.id < e.to){
                const auto &v = graph.nodes()[e.to];
                sf::Color col = e.blocked ? sf::Color::Red : sf::Color(180,180,180);
                lines.append(sf::Vertex(sf::Vector2f(u.x,u.y), col));
                lines.append(sf::Vertex(sf::Vector2f(v.x,v.y), col));
            }
        }
    }
    window.draw(lines);

    // highlight path
    if (!path.empty()){
        sf::VertexArray pathLines(sf::LinesStrip);
        for (int id : path){
            const auto &n = graph.nodes()[id];
            pathLines.append(sf::Vertex(sf::Vector2f(n.x,n.y), sf::Color::Blue));
        }
        window.draw(pathLines);
    }

    // draw nodes
    for (auto &n : graph.nodes()){
        sf::CircleShape c(6.f);
        c.setOrigin(6.f,6.f);
        c.setPosition(n.x, n.y);
        c.setFillColor(sf::Color::White);
        c.setOutlineColor(sf::Color::Black);
        c.setOutlineThickness(1.f);
        window.draw(c);
        const std::string label = std::to_string(n.id);
        if (fontLoaded) {
            sf::Text t;
            t.setFont(font);
            t.setString(label);
            t.setCharacterSize(12);
            t.setFillColor(sf::Color::Black);
            t.setPosition(n.x + 8.f, n.y - 8.f);
            window.draw(t);
        } else {
            drawBitmapText(label, {n.x + 8.f, n.y - 8.f}, 1.6f, sf::Color::Black);
        }
    }

    // draw src/dst
    if (stats.source>=0){ sf::CircleShape s(8.f); s.setOrigin(8,8); s.setPosition(graph.nodes()[stats.source].x, graph.nodes()[stats.source].y); s.setFillColor(sf::Color::Green); window.draw(s); }
    if (stats.destination>=0){ sf::CircleShape d(8.f); d.setOrigin(8,8); d.setPosition(graph.nodes()[stats.destination].x, graph.nodes()[stats.destination].y); d.setFillColor(sf::Color::Magenta); window.draw(d); }

    // HUD: draw route summary in top-left
    {
        sf::RectangleShape bg(sf::Vector2f(360.f, 178.f));
        bg.setFillColor(sf::Color(240,240,240,220));
        bg.setOutlineColor(sf::Color::Black);
        bg.setOutlineThickness(1.f);
        bg.setPosition(10.f, 10.f);
        window.draw(bg);

        std::string panel;
        panel += "ROUTE SUMMARY\n";
        panel += "SOURCE: "; panel += (stats.source >= 0 ? std::to_string(stats.source) : std::string("NONE")); panel += "\n";
        panel += "DEST: "; panel += (stats.destination >= 0 ? std::to_string(stats.destination) : std::string("NONE")); panel += "\n";
        panel += "ALGO: "; panel += stats.algorithmName; panel += "\n";
        panel += "DISTANCE: "; panel += std::to_string(static_cast<int>(stats.routeDistance)); panel += " UNITS\n";
        panel += "TRAVEL TIME: "; panel += std::to_string(static_cast<int>(stats.routeTravelTime)); panel += " UNITS\n";
        panel += "ALGO TIME: "; panel += std::to_string(static_cast<int>(stats.algorithmTimeMs)); panel += " MS\n";
        panel += "BLOCKED ROADS: "; panel += std::to_string(stats.blockedRoads); panel += "\n";
        panel += "PATH NODES: "; panel += std::to_string(static_cast<int>(stats.pathNodes));

        if (fontLoaded) {
            sf::Text info;
            info.setFont(font);
            info.setString(panel);
            info.setCharacterSize(14);
            info.setFillColor(sf::Color::Black);
            info.setPosition(16.f, 16.f);
            window.draw(info);
        } else {
            drawBitmapText(panel, {16.f, 16.f}, 1.5f, sf::Color::Black);
        }
    }

    // Control panel on the right
    {
        sf::RectangleShape panel(sf::Vector2f(260.f, 228.f));
        panel.setFillColor(sf::Color(30, 33, 44, 220));
        panel.setOutlineColor(sf::Color(60, 70, 90));
        panel.setOutlineThickness(1.f);
        panel.setPosition(710.f, 10.f);
        window.draw(panel);

        std::string title = "CONTROLS";
        if (fontLoaded) {
            sf::Text heading;
            heading.setFont(font);
            heading.setString(title);
            heading.setCharacterSize(16);
            heading.setFillColor(sf::Color::White);
            heading.setPosition(732.f, 16.f);
            window.draw(heading);
        } else {
            drawBitmapText(title, {732.f, 16.f}, 1.8f, sf::Color::White);
        }

        for (const auto& button : buttons) {
            sf::RectangleShape rect;
            rect.setPosition(button.bounds.left, button.bounds.top);
            rect.setSize({button.bounds.width, button.bounds.height});
            rect.setFillColor(sf::Color(52, 84, 130));
            rect.setOutlineColor(sf::Color::White);
            rect.setOutlineThickness(1.f);
            window.draw(rect);

            if (fontLoaded) {
                sf::Text label;
                label.setFont(font);
                label.setString(button.label);
                label.setCharacterSize(14);
                label.setFillColor(sf::Color::White);
                label.setPosition(button.bounds.left + 14.f, button.bounds.top + 8.f);
                window.draw(label);
            } else {
                drawBitmapText(button.label, {button.bounds.left + 10.f, button.bounds.top + 7.f}, 1.25f, sf::Color::White);
            }
        }
    }
}
