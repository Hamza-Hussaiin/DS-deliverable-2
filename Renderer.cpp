#include "Renderer.h"
#include <cmath>

Renderer::Renderer()
{
    font = 0;
}

void Renderer::setfont(sf::Font* value)
{
    font = value;
}

void Renderer::drawtext(sf::RenderWindow& window, std::string text, float x, float y, int size, sf::Color color)
{
    if (font == 0)
    {
        return;
    }
    sf::Text item;
    item.setFont(*font);
    item.setString(text);
    item.setCharacterSize(size);
    item.setFillColor(color);
    item.setPosition(x, y);
    window.draw(item);
}

void Renderer::drawbutton(sf::RenderWindow& window, float x, float y, float w, float h, std::string label, bool active)
{
    sf::RectangleShape box;
    box.setPosition(x, y);
    box.setSize(sf::Vector2f(w, h));
    if (active)
    {
        box.setFillColor(sf::Color(70, 70, 70));
    }
    else
    {
        box.setFillColor(sf::Color(35, 35, 35));
    }
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(1);
    window.draw(box);
    drawtext(window, label, x + 10, y + 8, 16, sf::Color::White);
}

bool Renderer::buttonclicked(float mousex, float mousey, float x, float y, float w, float h)
{
    if (mousex >= x && mousex <= x + w && mousey >= y && mousey <= y + h)
    {
        return true;
    }
    return false;
}

int Renderer::nodeclicked(Graph& graph, float mousex, float mousey)
{
    int i = 0;
    while (i < graph.getvertexcount())
    {
        vertex v = graph.getvertex(i);
        float dx = mousex - v.x;
        float dy = mousey - v.y;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist <= 26)
        {
            return i;
        }
        i = i + 1;
    }
    return -1;
}

void Renderer::drawgraph(sf::RenderWindow& window, Graph& graph, dynarray<algostep>& steps, int stepindex, int selectednode, algoresult& result, int leveltype)
{
    bool visited[16];
    int i = 0;
    while (i < 16)
    {
        visited[i] = false;
        i = i + 1;
    }
    int currentnode = -1;
    int currentfrom = -1;
    int currentto = -1;
    int s = 0;
    while (s < stepindex && s < steps.size())
    {
        algostep step = steps.get(s);
        if (step.node >= 0)
        {
            visited[step.node] = true;
        }
        if (step.to >= 0)
        {
            visited[step.to] = true;
        }
        if (s == stepindex - 1)
        {
            currentnode = step.node;
            currentfrom = step.from;
            currentto = step.to;
        }
        s = s + 1;
    }

    // edges first, nodes on top
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        vertex a = graph.getvertex(ed.from);
        vertex b = graph.getvertex(ed.to);
        sf::Color color = sf::Color(150, 150, 150);
        float thickness = 2;
        if (ed.from == currentfrom && ed.to == currentto)
        {
            color = sf::Color(255, 200, 0);
            thickness = 4;
        }
        if (!ed.directed && ed.from == currentto && ed.to == currentfrom)
        {
            color = sf::Color(255, 200, 0);
            thickness = 4;
        }
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = sqrt(dx * dx + dy * dy);
        if (len < 1)
        {
            len = 1;
        }
        float ux = dx / len;
        float uy = dy / len;
        float px = -uy;
        float py = ux;
        sf::Vertex quad[4];
        quad[0].position = sf::Vector2f(a.x + px * thickness, a.y + py * thickness);
        quad[1].position = sf::Vector2f(a.x - px * thickness, a.y - py * thickness);
        quad[2].position = sf::Vector2f(b.x - px * thickness, b.y - py * thickness);
        quad[3].position = sf::Vector2f(b.x + px * thickness, b.y + py * thickness);
        int q = 0;
        while (q < 4)
        {
            quad[q].color = color;
            q = q + 1;
        }
        window.draw(quad, 4, sf::Quads);
        if (ed.directed)
        {
            sf::CircleShape arrow(7, 3);
            arrow.setFillColor(color);
            arrow.setPosition(b.x - ux * 30 - 7, b.y - uy * 30 - 7);
            window.draw(arrow);
        }
        std::string label = "";
        if (leveltype == 9)
        {
            label = inttostring(ed.capacity);
        }
        else if (leveltype == 2 || leveltype == 3 || leveltype == 4 || leveltype == 5)
        {
            label = inttostring(ed.weight);
        }
        if (label != "")
        {
            drawtext(window, label, (a.x + b.x) / 2 + 5, (a.y + b.y) / 2 - 10, 14, sf::Color::Yellow);
        }
        e = e + 1;
    }

    int v = 0;
    while (v < graph.getvertexcount())
    {
        vertex node = graph.getvertex(v);
        sf::CircleShape circle(24);
        circle.setPosition(node.x - 24, node.y - 24);
        sf::Color fill = sf::Color(110, 110, 110);
        if (visited[v])
        {
            fill = sf::Color(40, 130, 130);
        }
        if (v == currentnode || v == currentto)
        {
            fill = sf::Color(255, 200, 0);
        }
        if (v == selectednode)
        {
            fill = sf::Color(70, 160, 255);
        }
        if (leveltype == 7 && result.color[v] != -1 && stepindex > 0)
        {
            if (result.color[v] == 0)
            {
                fill = sf::Color(70, 160, 255);
            }
            else
            {
                fill = sf::Color(255, 140, 60);
            }
        }
        circle.setFillColor(fill);
        circle.setOutlineColor(sf::Color::White);
        circle.setOutlineThickness(2);
        window.draw(circle);
        drawtext(window, node.label, node.x - 22, node.y - 9, 12, sf::Color::White);
        v = v + 1;
    }
}
