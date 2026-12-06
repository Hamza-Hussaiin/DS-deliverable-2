#ifndef RENDERER_H
#define RENDERER_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Graph.h"
#include "GraphAlgorithms.h"
#include "Containers.h"

class Renderer
{
private:
    sf::Font* font;

public:
    Renderer();

    void setfont(sf::Font* value);
    void drawgraph(sf::RenderWindow& window, Graph& graph, dynarray<algostep>& steps, int stepindex, int selectednode, algoresult& result, int leveltype);
    void drawbutton(sf::RenderWindow& window, float x, float y, float w, float h, std::string label, bool active);
    void drawtext(sf::RenderWindow& window, std::string text, float x, float y, int size, sf::Color color);
    bool buttonclicked(float mousex, float mousey, float x, float y, float w, float h);
    int nodeclicked(Graph& graph, float mousex, float mousey);
};

#endif
