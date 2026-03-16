#pragma once
#include "Maze.h"
#include <vector>

class PathFinder
{
public:

    void search(Maze& maze, Pos start, Pos goal);
    void draw(Maze& maze);


    std::vector<std::vector<int>> dist;
    std::vector<std::vector<Pos>> prev;
    std::vector<Pos> path;
};