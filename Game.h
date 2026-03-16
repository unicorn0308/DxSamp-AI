#pragma once
#include "Maze.h"
#include "Player.h"
#include "PathFinder.h"

class Game
{
public:

    void init();
    void update();
    void draw();

    bool autoMoveFlag = false;

    Maze maze;
    Player player;
    PathFinder path;

    Pos goal;
};