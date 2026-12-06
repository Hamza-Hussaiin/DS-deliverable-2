#include "Game.h"

Game::Game()
{
    window.create(sf::VideoMode(1100, 650), "Vault Heist: The Escape Network");
    fontloaded = font.loadFromFile("assets/font.ttf");
    if (!fontloaded)
    {
        fontloaded = font.loadFromFile("font.ttf");
    }
    renderer.setfont(&font);
    bgloaded = bgtexture.loadFromFile("assets/menu_bg.jpg");
    soundsloaded = clickbuffer.loadFromFile("assets/click.wav");
    soundsloaded = stepbuffer.loadFromFile("assets/step.wav") && soundsloaded;
    soundsloaded = winbuffer.loadFromFile("assets/win.wav") && soundsloaded;
    soundsloaded = failbuffer.loadFromFile("assets/fail.wav") && soundsloaded;
    showhint = false;
    fullscreen = false;
    fixview();
    screen = 0;
    currentindex = 0;
    selectednode = -1;
    valid = false;
    int i = 0;
    while (i < 10)
    {
        completed[i] = false;
        starsforlevel[i] = 0;
        i = i + 1;
    }
    manager.loadlevels();
}

void Game::applyheat(algostep step)
{
    // short note: only Dijkstra settle steps carry a road cost
    if (currentlevel.type == 2 && step.from == -1 && step.value > 0)
    {
        score.addheat(step.value);
    }
}

void Game::registermistake()
{
    score.addmistake();
    if (currentlevel.type != 2)
    {
        score.addheat(2);
    }
}

void Game::playsound(sf::SoundBuffer& buffer)
{
    if (soundsloaded)
    {
        sound.setBuffer(buffer);
        sound.play();
    }
}

void Game::drawbackground()
{
    if (bgloaded)
    {
        sf::Sprite sprite;
        sprite.setTexture(bgtexture);
        sf::Vector2u size = bgtexture.getSize();
        sprite.setScale(1100.0f / (float)size.x, 650.0f / (float)size.y);
        window.draw(sprite);
        sf::RectangleShape shade;
        shade.setPosition(0, 0);
        shade.setSize(sf::Vector2f(1100, 650));
        shade.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(shade);
    }
}

void Game::fixview()
{
    // short note: keep the 1100x650 game area in shape at any window size
    float windowwidth = (float)window.getSize().x;
    float windowheight = (float)window.getSize().y;
    float scale = windowwidth / 1100.0f;
    float yscale = windowheight / 650.0f;
    if (yscale < scale)
    {
        scale = yscale;
    }
    float viewwidth = 1100.0f * scale / windowwidth;
    float viewheight = 650.0f * scale / windowheight;
    view.setSize(1100.0f, 650.0f);
    view.setCenter(550.0f, 325.0f);
    view.setViewport(sf::FloatRect((1.0f - viewwidth) / 2.0f, (1.0f - viewheight) / 2.0f, viewwidth, viewheight));
    window.setView(view);
}

void Game::setfullscreen(bool on)
{
    fullscreen = on;
    if (fullscreen)
    {
        window.create(sf::VideoMode::getDesktopMode(), "Vault Heist: The Escape Network", sf::Style::Fullscreen);
    }
    else
    {
        window.create(sf::VideoMode(1100, 650), "Vault Heist: The Escape Network");
    }
    fixview();
}

void Game::loadlevel(int index)
{
    currentindex = index;
    currentlevel = manager.getlevel(index);
    steps.clear();
    selectednode = -1;
    showhint = false;
    notice = "";
    valid = false;
    summary = "";
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int i = 0;
    while (i < 16)
    {
        result.color[i] = -1;
        result.dist[i] = 0;
        result.parent[i] = -1;
        i = i + 1;
    }
    extra.count = 0;
    extra.edgecount = 0;

    Graph graph = currentlevel.graph;
    int type = currentlevel.type;
    if (type == 0)
    {
        score.resetforlevel();
        algostep step;
        step.node = -1;
        step.from = -1;
        step.to = -1;
        step.value = 0;
        step.text = "Adjacency list is ready in the state panel.";
        steps.push(step);
        step.text = "Adjacency matrix is ready in the state panel.";
        steps.push(step);
        step.text = "Edge list is ready in the state panel. Degree of Bridge is 3.";
        steps.push(step);
        valid = true;
        summary = "Bridge has degree 3. Vault neighbours are Market and Bridge.";
    }
    else if (type == 1)
    {
        score.resetforlevel();
        dynarray<algostep> bfssteps;
        algoresult bfs = algorithms.runbfs(graph, currentlevel.source, bfssteps);
        int k = 0;
        while (k < bfssteps.size())
        {
            steps.push(bfssteps.get(k));
            k = k + 1;
        }
        dynarray<algostep> dfssteps;
        algoresult dfs = algorithms.rundfs(graph, currentlevel.source, dfssteps);
        algostep note;
        note.node = -1;
        note.from = -1;
        note.to = -1;
        note.value = 0;
        note.text = "DFS order: Vault Market Park Bridge Port Airfield";
        steps.push(note);
        note.text = "Components: 1. Cycle in undirected graph: yes";
        steps.push(note);
        result = bfs;
        valid = validator.checktraversal(graph, bfs) && dfs.count == 6;
        summary = "BFS: Vault Market Bridge Park Port Airfield. DFS visits all 6. Components: 1. Cycle: yes.";
    }
    else if (type == 2)
    {
        score.resetforroute(currentlevel.expected);
        result = algorithms.rundijkstra(graph, currentlevel.source, steps);
        valid = result.ok && validator.checkpath(graph, result, currentlevel.source, currentlevel.target);
        summary = "Shortest distance to Airfield is 8. Path: Vault Market Bridge Park Port Airfield.";
    }
    else if (type == 3)
    {
        score.resetforlevel();
        result = algorithms.runbellmanford(graph, currentlevel.source, steps);
        valid = result.ok && validator.checkpath(graph, result, currentlevel.source, currentlevel.target);
        summary = "Cheapest distance to Airfield is 3, using the negative toll edge. No reachable negative cycle.";
    }
    else if (type == 4)
    {
        score.resetforlevel();
        result = algorithms.runkruskal(graph, steps);
        valid = validator.checkmst(graph, result);
        summary = "MST total weight is 12 with 5 edges. Kruskal and Prim give the same total.";
    }
    else if (type == 5)
    {
        score.resetforlevel();
        result = algorithms.runprim(graph, currentlevel.source, steps);
        valid = validator.checkmst(graph, result);
        summary = "MST total weight is 12 with 5 edges. Kruskal and Prim give the same total.";
    }
    else if (type == 6)
    {
        score.resetforlevel();
        result = algorithms.runtoposort(graph, steps);
        valid = validator.checktopo(graph, result);
        summary = "One valid order is Plan Tools Crew Tunnel Alarm Escape. Every edge goes forward in this order.";
    }
    else if (type == 7)
    {
        score.resetforlevel();
        result = algorithms.runbipartite(graph, steps);
        valid = validator.checkbipartite(graph, result);
        summary = "The graph is bipartite. Group 0: A B C. Group 1: D E F. No edge joins the same group.";
    }
    else if (type == 8)
    {
        score.resetforlevel();
        algoresult bridges;
        algoresult points;
        algorithms.findbridgesandpoints(graph, steps, bridges, points);
        result = bridges;
        extra = points;
        valid = validator.checkbridges(graph, bridges) && points.count == 2;
        summary = "Only bridge is C-D. Articulation points are C and D.";
    }
    else if (type == 9)
    {
        score.resetforlevel();
        result = algorithms.runmaxflow(graph, currentlevel.source, currentlevel.target, steps);
        valid = validator.checkflow(graph, result, currentlevel.source, currentlevel.target) && result.total == currentlevel.expected;
        summary = "Max flow is 14. It equals the source cut capacity 8 + 6 = 14, so max flow = min cut here.";
    }
    controller.reset(steps.size());
    screen = 2;
}

void Game::finishlevel()
{
    if (valid && !score.budgetover())
    {
        playsound(winbuffer);
    }
    else
    {
        playsound(failbuffer);
    }
    int stars = score.calculatestars(valid && !score.budgetover());
    if (valid && !score.budgetover())
    {
        completed[currentindex] = true;
        if (stars > starsforlevel[currentindex])
        {
            starsforlevel[currentindex] = stars;
        }
    }
    screen = 3;
}

void Game::drawmenu()
{
    drawbackground();
    renderer.drawtext(window, "VAULT HEIST", 60, 60, 48, sf::Color::Yellow);
    renderer.drawtext(window, "The Escape Network - Deliverable 2", 60, 120, 24, sf::Color::White);
    renderer.drawtext(window, "The thief is out of the vault. Cross the city and reach the Airfield.", 60, 170, 16, sf::Color::White);
    renderer.drawtext(window, "Districts are vertices. Streets are edges.", 60, 200, 16, sf::Color::White);
    renderer.drawtext(window, "Use Step to watch each algorithm work, one state at a time.", 60, 230, 16, sf::Color::White);
    renderer.drawbutton(window, 60, 300, 260, 44, "Start Campaign", true);
    renderer.drawbutton(window, 60, 360, 260, 44, "Exit", true);
    renderer.drawtext(window, "Press F11 for full screen. Press F11 again to go back.", 60, 440, 13, sf::Color(180, 180, 180));
    if (!fontloaded)
    {
        // font file is copied from the Deliverable 1 assets folder, see README
    }
}

void Game::drawcampaign()
{
    drawbackground();
    renderer.drawtext(window, "CAMPAIGN MAP - 5 Acts, 10 Missions", 50, 30, 28, sf::Color::Yellow);
    int i = 0;
    while (i < 10)
    {
        leveldef level = manager.getlevel(i);
        float x = 50 + (i % 2) * 520;
        float y = 90 + (i / 2) * 95;
        bool unlocked = i == 0 || completed[i - 1];
        std::string label = level.code + "  " + level.title;
        if (completed[i])
        {
            label = label + "  - Done, stars: " + inttostring(starsforlevel[i]);
        }
        else if (!unlocked)
        {
            label = label + "  - Locked";
        }
        renderer.drawbutton(window, x, y, 480, 52, label, unlocked);
        renderer.drawtext(window, level.topic, x + 10, y + 30, 13, sf::Color(180, 180, 180));
        i = i + 1;
    }
    renderer.drawbutton(window, 50, 580, 160, 40, "Back", true);
}

void Game::drawlevel()
{
    renderer.drawtext(window, currentlevel.code + "  " + currentlevel.title, 30, 15, 26, sf::Color::Yellow);
    renderer.drawtext(window, currentlevel.topic, 30, 48, 15, sf::Color::White);
    Graph graph = currentlevel.graph;
    renderer.drawgraph(window, graph, steps, controller.getstepindex(), selectednode, result, currentlevel.type);
    std::string paneltext = panel.buildpaneltext(graph, result, extra, currentlevel.type, selectednode);
    algostep step = controller.currentstep(steps);
    std::string steptext = step.text;
    if (notice != "")
    {
        steptext = notice;
    }
    panel.drawpanel(window, renderer, steptext, paneltext, controller.getstepindex(), controller.gettotalsteps(), score.getheat(), score.getheatlimit(), score.getmistakes());
    if (showhint)
    {
        // short note: wrap the hint word by word above the mission text
        std::string hintline = "";
        std::string hintword = "";
        float hinty = 508;
        int hi = 0;
        while (hi <= (int)currentlevel.hint.size())
        {
            if (hi == (int)currentlevel.hint.size() || currentlevel.hint[hi] == ' ')
            {
                if ((int)hintline.size() + (int)hintword.size() + 1 > 94 && hintline.size() > 0)
                {
                    renderer.drawtext(window, hintline, 30, hinty, 13, sf::Color::Yellow);
                    hinty = hinty + 16;
                    hintline = hintword;
                }
                else
                {
                    if (hintline.size() > 0)
                    {
                        hintline = hintline + " ";
                    }
                    hintline = hintline + hintword;
                }
                hintword = "";
                if (hi == (int)currentlevel.hint.size())
                {
                    break;
                }
            }
            else
            {
                hintword = hintword + currentlevel.hint[hi];
            }
            hi = hi + 1;
        }
        if (hintline.size() > 0)
        {
            renderer.drawtext(window, hintline, 30, hinty, 13, sf::Color::Yellow);
        }
    }
    renderer.drawtext(window, currentlevel.mission, 30, 560, 13, sf::Color(200, 200, 200));
    renderer.drawbutton(window, 30, 585, 110, 40, "Step", true);
    renderer.drawbutton(window, 155, 585, 110, 40, "Run", true);
    renderer.drawbutton(window, 280, 585, 110, 40, "Restart", true);
    renderer.drawbutton(window, 405, 585, 140, 40, "Check Result", true);
    renderer.drawbutton(window, 560, 585, 110, 40, "Back", true);
    if (showhint)
    {
        renderer.drawbutton(window, 685, 585, 110, 40, "Hide Hint", true);
    }
    else
    {
        renderer.drawbutton(window, 685, 585, 110, 40, "Hint", true);
    }
}

void Game::drawresult()
{
    int stars = score.getstars();
    if (valid && !score.budgetover())
    {
        renderer.drawtext(window, "MISSION COMPLETE", 60, 60, 40, sf::Color::Green);
        renderer.drawtext(window, "Stars: " + inttostring(stars) + " / 3", 60, 120, 24, sf::Color::Yellow);
    }
    else
    {
        renderer.drawtext(window, "MISSION FAILED", 60, 60, 40, sf::Color::Red);
        renderer.drawtext(window, "Stars: 0 / 3", 60, 120, 24, sf::Color::Yellow);
    }
    renderer.drawtext(window, currentlevel.code + "  " + currentlevel.title, 60, 170, 20, sf::Color::White);
    renderer.drawtext(window, "Reference answer:", 60, 220, 18, sf::Color::Yellow);
    renderer.drawtext(window, summary, 60, 250, 15, sf::Color::White);
    renderer.drawtext(window, "Heat: " + inttostring(score.getheat()) + "   Mistakes: " + inttostring(score.getmistakes()) + "   Time: " + inttostring(score.elapsedseconds()) + " sec", 60, 300, 15, sf::Color::White);
    renderer.drawbutton(window, 60, 360, 200, 44, "Campaign Map", true);
    renderer.drawbutton(window, 280, 360, 200, 44, "Play Again", true);
}

void Game::handlemenuclick(float x, float y)
{
    if (renderer.buttonclicked(x, y, 60, 300, 260, 44))
    {
        screen = 1;
    }
    else if (renderer.buttonclicked(x, y, 60, 360, 260, 44))
    {
        window.close();
    }
}

void Game::handlecampaignclick(float x, float y)
{
    if (renderer.buttonclicked(x, y, 50, 580, 160, 40))
    {
        screen = 0;
        return;
    }
    int i = 0;
    while (i < 10)
    {
        float bx = 50 + (i % 2) * 520;
        float by = 90 + (i / 2) * 95;
        bool unlocked = i == 0 || completed[i - 1];
        if (unlocked && renderer.buttonclicked(x, y, bx, by, 480, 52))
        {
            loadlevel(i);
            return;
        }
        i = i + 1;
    }
}

void Game::handlelevelclick(float x, float y)
{
    if (renderer.buttonclicked(x, y, 685, 585, 110, 40))
    {
        showhint = !showhint;
        return;
    }
    if (renderer.buttonclicked(x, y, 30, 585, 110, 40))
    {
        if (!controller.stepforward())
        {
            notice = "All steps are shown. Press Check Result to see your result.";
            registermistake();
        }
        else
        {
            notice = "";
            playsound(stepbuffer);
            algostep step = controller.currentstep(steps);
            applyheat(step);
        }
        return;
    }
    if (renderer.buttonclicked(x, y, 155, 585, 110, 40))
    {
        int i = controller.getstepindex();
        while (i < steps.size())
        {
            applyheat(steps.get(i));
            i = i + 1;
        }
        controller.runtoend();
        notice = "";
        playsound(stepbuffer);
        return;
    }
    if (renderer.buttonclicked(x, y, 280, 585, 110, 40))
    {
        loadlevel(currentindex);
        return;
    }
    if (renderer.buttonclicked(x, y, 405, 585, 140, 40))
    {
        if (controller.finished())
        {
            finishlevel();
        }
        else
        {
            notice = "The mission is not finished yet. Press Run, or press Step until the end, then press Check Result.";
            registermistake();
        }
        return;
    }
    if (renderer.buttonclicked(x, y, 560, 585, 110, 40))
    {
        screen = 1;
        return;
    }
    Graph graph = currentlevel.graph;
    int node = renderer.nodeclicked(graph, x, y);
    if (node >= 0)
    {
        selectednode = node;
    }
}

void Game::handleresultclick(float x, float y)
{
    if (renderer.buttonclicked(x, y, 60, 360, 200, 44))
    {
        screen = 1;
    }
    else if (renderer.buttonclicked(x, y, 280, 360, 200, 44))
    {
        loadlevel(currentindex);
    }
}

void Game::run()
{
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            if (event.type == sf::Event::Resized)
            {
                fixview();
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F11)
            {
                setfullscreen(!fullscreen);
            }
            if (event.type == sf::Event::MouseButtonPressed)
            {
                playsound(clickbuffer);
                sf::Vector2f pos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y), view);
                float x = pos.x;
                float y = pos.y;
                if (screen == 0)
                {
                    handlemenuclick(x, y);
                }
                else if (screen == 1)
                {
                    handlecampaignclick(x, y);
                }
                else if (screen == 2)
                {
                    handlelevelclick(x, y);
                }
                else if (screen == 3)
                {
                    handleresultclick(x, y);
                }
            }
        }
        window.clear(sf::Color(15, 15, 20));
        if (screen == 0)
        {
            drawmenu();
        }
        else if (screen == 1)
        {
            drawcampaign();
        }
        else if (screen == 2)
        {
            drawlevel();
        }
        else if (screen == 3)
        {
            drawresult();
        }
        window.display();
    }
}
