#pragma once
#include <vector>
#include <random>

struct Pos
{
    int x;
    int y;

    bool operator<(const Pos& other) const
    {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

class Maze
{
public:

    Maze();
    bool inBounds(int x, int y);
    void init();
    void generate();
    void draw();


    static const int MAP_W = 31;
    static const int MAP_H = 21;
    static const int TILE = 32;

    std::vector<std::vector<int>> grid;

   

private:

    std::mt19937 rng;
};