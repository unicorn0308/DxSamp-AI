#pragma once
#include "Maze.h"

class Player
{
public:
   
   void init();
   void update(Maze& maze);
   void draw(Maze& maze);

    Pos pos;
    
    void autoMove(const std::vector<Pos>& path);
};