#ifndef STATEPANEL_H
#define STATEPANEL_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Graph.h"
#include "GraphAlgorithms.h"
#include "Renderer.h"

class StatePanel
{
public:
    StatePanel();

    std::string buildpaneltext(Graph& graph, algoresult& result, algoresult& extra, int leveltype, int selectednode);
    void drawpanel(sf::RenderWindow& window, Renderer& renderer, std::string steptext, std::string paneltext, int stepindex, int totalsteps, int heat, int heatlimit, int mistakes);
};

#endif
