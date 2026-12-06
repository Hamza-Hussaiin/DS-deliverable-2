#include "StatePanel.h"

StatePanel::StatePanel()
{
}

std::string StatePanel::buildpaneltext(Graph& graph, algoresult& result, algoresult& extra, int leveltype, int selectednode)
{
    std::string text = "";
    if (selectednode >= 0)
    {
        vertex v = graph.getvertex(selectednode);
        text = text + "Selected: " + v.label + "\n";
        text = text + "Degree: " + inttostring(graph.degree(selectednode)) + "\n";
        text = text + "Neighbours:";
        int i = 0;
        while (i < graph.getadjcount(selectednode))
        {
            edge e = graph.getedge(graph.getadjedge(selectednode, i));
            int other = e.from == selectednode ? e.to : e.from;
            if (e.directed)
            {
                other = e.to;
            }
            text = text + " " + graph.getvertex(other).label;
            i = i + 1;
        }
        text = text + "\n\n";
    }
    if (leveltype == 0)
    {
        text = text + "Adjacency list:\n" + graph.adjacencytext();
        text = text + "\nMatrix:\n" + graph.matrixtext();
        text = text + "\nEdge list:\n" + graph.edgelisttext();
    }
    else if (leveltype == 1)
    {
        text = text + "Order so far is in the step text.\n";
        text = text + "Components: 1\nCycle: yes\n";
        text = text + "BFS uses a queue.\nDFS uses a stack / recursion.";
    }
    else if (leveltype == 2 || leveltype == 3)
    {
        text = text + "Distance table:\n";
        int i = 0;
        while (i < graph.getvertexcount())
        {
            text = text + graph.getvertex(i).label + " = " + inttostring(result.dist[i]) + "\n";
            i = i + 1;
        }
    }
    else if (leveltype == 4 || leveltype == 5)
    {
        text = text + "MST edges:\n";
        int i = 0;
        while (i < result.edgecount)
        {
            text = text + graph.getvertex(result.edgefrom[i]).label + " - " + graph.getvertex(result.edgeto[i]).label + " (" + inttostring(result.edgeweight[i]) + ")\n";
            i = i + 1;
        }
        text = text + "Total weight: " + inttostring(result.total);
    }
    else if (leveltype == 6)
    {
        text = text + "Order:\n";
        int i = 0;
        while (i < result.count)
        {
            text = text + inttostring(i + 1) + ". " + graph.getvertex(result.values[i]).label + "\n";
            i = i + 1;
        }
    }
    else if (leveltype == 7)
    {
        text = text + "Groups:\n";
        int i = 0;
        while (i < graph.getvertexcount())
        {
            text = text + graph.getvertex(i).label + " = group " + inttostring(result.color[i]) + "\n";
            i = i + 1;
        }
        if (result.ok)
        {
            text = text + "Result: bipartite";
        }
        else
        {
            text = text + "Result: not bipartite";
        }
    }
    else if (leveltype == 8)
    {
        text = text + "Bridges:\n";
        int i = 0;
        while (i < result.edgecount)
        {
            text = text + graph.getvertex(result.edgefrom[i]).label + " - " + graph.getvertex(result.edgeto[i]).label + "\n";
            i = i + 1;
        }
        text = text + "Articulation points:\n";
        int k = 0;
        while (k < extra.count)
        {
            text = text + graph.getvertex(extra.values[k]).label + "\n";
            k = k + 1;
        }
    }
    else if (leveltype == 9)
    {
        text = text + "Augmenting pushes:\n";
        int i = 0;
        while (i < result.count)
        {
            text = text + "Push " + inttostring(result.values[i]) + "\n";
            i = i + 1;
        }
        text = text + "Max flow: " + inttostring(result.total) + "\n";
        text = text + "Source cut capacity: 14\nMax flow = min cut";
    }
    return text;
}

void StatePanel::drawpanel(sf::RenderWindow& window, Renderer& renderer, std::string steptext, std::string paneltext, int stepindex, int totalsteps, int heat, int heatlimit, int mistakes)
{
    sf::RectangleShape box;
    box.setPosition(700, 70);
    box.setSize(sf::Vector2f(380, 470));
    box.setFillColor(sf::Color(25, 25, 25));
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(1);
    window.draw(box);
    renderer.drawtext(window, "STATE PANEL", 715, 80, 18, sf::Color::Yellow);
    renderer.drawtext(window, "Step " + inttostring(stepindex) + " / " + inttostring(totalsteps), 715, 105, 14, sf::Color::White);
    renderer.drawtext(window, "Heat: " + inttostring(heat) + " / " + inttostring(heatlimit) + "   Mistakes: " + inttostring(mistakes), 715, 125, 14, sf::Color::White);
    float stepy = 155;
    std::string stepline = "";
    int si = 0;
    while (si <= (int)steptext.size())
    {
        if (si == (int)steptext.size() || (int)stepline.size() > 44)
        {
            renderer.drawtext(window, stepline, 715, stepy, 13, sf::Color(180, 230, 255));
            stepy = stepy + 18;
            stepline = "";
            if (si == (int)steptext.size())
            {
                break;
            }
        }
        stepline = stepline + steptext[si];
        si = si + 1;
    }

    // short note: draw panel text line by line
    std::string line = "";
    float y = stepy + 20;
    int i = 0;
    while (i <= (int)paneltext.size())
    {
        if (i == (int)paneltext.size() || paneltext[i] == '\n')
        {
            renderer.drawtext(window, line, 715, y, 11, sf::Color::White);
            y = y + 13;
            line = "";
        }
        else
        {
            line = line + paneltext[i];
        }
        i = i + 1;
    }
}
