#include "Maze.h"
#include "DxLib.h"
#include <stack>
#include <chrono>

Maze::Maze()
{
    grid.resize(MAP_H, std::vector<int>(MAP_W));
}

bool Maze::inBounds(int x, int y)
{
    return x >= 0 && x < MAP_W && y >= 0 && y < MAP_H;
}

void Maze::init()
{
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            grid[y][x] = 0;
}

void Maze::generate()
{
    init();

    rng.seed((unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count());

    const int dx[4] = { 2,-2,0,0 };
    const int dy[4] = { 0,0,2,-2 };

    std::stack<Pos> st;

    st.push({ 1,1 });

    grid[1][1] = 1;

    while (!st.empty())
    {
        Pos cur = st.top();

        std::vector<int> dirs;

        for (int i = 0; i < 4; i++)
        {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (inBounds(nx, ny) && grid[ny][nx] == 0)
                dirs.push_back(i);
        }

        if (dirs.empty())
        {
            st.pop();
            continue;
        }

        std::uniform_int_distribution<int> r(0, dirs.size() - 1);

        int d = dirs[r(rng)];

        int nx = cur.x + dx[d];
        int ny = cur.y + dy[d];

        int wx = cur.x + dx[d] / 2;
        int wy = cur.y + dy[d] / 2;

        grid[wy][wx] = 1;
        grid[ny][nx] = 1;

        st.push({ nx,ny });
    }
}

void Maze::draw()
{
    for (int y = 0; y < MAP_H; y++)
    {
        for (int x = 0; x < MAP_W; x++)
        {
            int px = x * TILE;
            int py = y * TILE;

            if (grid[y][x] == 0)
                DrawBox(px, py, px + TILE - 1, py + TILE - 1, GetColor(50, 50, 50), TRUE);
            else
                DrawBox(px, py, px + TILE - 1, py + TILE - 1, GetColor(220, 220, 220), TRUE);
        }
    }
}