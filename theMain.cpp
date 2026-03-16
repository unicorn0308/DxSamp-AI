#include "DxLib.h"
#include "Game.h"
#include "Maze.h"
#include "input.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    Game game;

    int screenW = game.maze.MAP_W * game.maze.TILE;
    int screenH = game.maze.MAP_H * game.maze.TILE;

    ChangeWindowMode(TRUE);

    SetGraphMode(screenW, screenH, 32);

    if (DxLib_Init() == -1) return -1;

    SetDrawScreen(DX_SCREEN_BACK);

    game.init();

    while (ProcessMessage() == 0)
    {
        ClearDrawScreen();

        game.update();
        game.draw();

        ScreenFlip();
    }

    DxLib_End();

    return 0;
}