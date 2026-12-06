#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include "LevelManager.h"
#include "GraphAlgorithms.h"
#include "Validator.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "ScoreManager.h"
#include "Controller.h"

class Game
{
private:
    sf::RenderWindow window;
    sf::Font font;
    bool fontloaded;
    int screen;
    LevelManager manager;
    Renderer renderer;
    StatePanel panel;
    ScoreManager score;
    Controller controller;
    GraphAlgorithms algorithms;
    Validator validator;

    leveldef currentlevel;
    int currentindex;
    dynarray<algostep> steps;
    algoresult result;
    algoresult extra;
    bool valid;
    std::string summary;
    int selectednode;
    bool completed[10];
    int starsforlevel[10];
    bool showhint;
    std::string notice;
    sf::View view;
    bool fullscreen;
    sf::Texture bgtexture;
    bool bgloaded;
    sf::SoundBuffer clickbuffer;
    sf::SoundBuffer stepbuffer;
    sf::SoundBuffer winbuffer;
    sf::SoundBuffer failbuffer;
    sf::Sound sound;
    bool soundsloaded;

    void playsound(sf::SoundBuffer& buffer);
    void applyheat(algostep step);
    void registermistake();
    void drawbackground();
    void fixview();
    void setfullscreen(bool on);
    void loadlevel(int index);
    void finishlevel();
    void drawmenu();
    void drawcampaign();
    void drawlevel();
    void drawresult();
    void handlemenuclick(float x, float y);
    void handlecampaignclick(float x, float y);
    void handlelevelclick(float x, float y);
    void handleresultclick(float x, float y);

public:
    Game();

    void run();
};

#endif
