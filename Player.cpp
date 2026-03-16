#include "Player.h"
#include "DxLib.h"

void Player::init()
{
    pos = { 1,1 };
}

void Player::update(Maze& maze)
{
    int nx = pos.x;
    int ny = pos.y;

    if (CheckHitKey(KEY_INPUT_W)) ny--;
    else if (CheckHitKey(KEY_INPUT_S)) ny++;
    else if (CheckHitKey(KEY_INPUT_A)) nx--;
    else if (CheckHitKey(KEY_INPUT_D)) nx++;

    if (maze.inBounds(nx, ny) && maze.grid[ny][nx] == 1)
    {
        pos.x = nx;
        pos.y = ny;
    }
}

void Player::draw(Maze& maze)
{
    int t = maze.TILE;

    DrawBox(
        pos.x * t,
        pos.y * t,
        pos.x * t + t - 1,
        pos.y * t + t - 1,
        GetColor(255, 0, 0),
        TRUE
    );
}

void Player::autoMove(const std::vector<Pos>& path)
{
    static int index = 0;

    if (path.empty()) return;

    if (index < path.size())
    {
        pos = path[index];
        index++;
    }
}
