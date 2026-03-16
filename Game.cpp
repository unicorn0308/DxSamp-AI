#include "Game.h"
#include "DxLib.h"

void Game::init()
{
    maze.generate();

    player.init();

    goal = { maze.MAP_W - 2, maze.MAP_H - 2 };
}

void Game::update()
{
    if (CheckHitKey(KEY_INPUT_P))
    {
        path.search(maze, player.pos, goal);
    }

    if (CheckHitKey(KEY_INPUT_O))
    {
        autoMoveFlag = true;
    }

    if (!autoMoveFlag)
    {
        player.update(maze);
    }
    else
    {
        player.autoMove(path.path);
    }

    if (CheckHitKey(KEY_INPUT_R))
    {
        maze.generate();
        player.init();
        autoMoveFlag = false;
    }
}

void Game::draw()
{
    maze.draw();

    path.draw(maze);

    //ÉSÅ[ÉãÇï`âÊ
    DrawBox(
        goal.x * maze.TILE,
        goal.y * maze.TILE,
        goal.x * maze.TILE + maze.TILE - 1,
        goal.y * maze.TILE + maze.TILE - 1,
        GetColor(255, 255, 0),
        TRUE
    );

    player.draw(maze);
}