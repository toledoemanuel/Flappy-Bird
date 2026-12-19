#include "Game.h"
#include "raylib.h"
using namespace std;

Game::Game()
{
    ScreenWidth = 800;
    ScreenHeight = 600;
    targetFps = 60;

    InitWindow(ScreenWidth, ScreenHeight, "Sky Flight");

    SetTargetFPS(targetFps);
}

Game::~Game()
{
    CloseWindow();
}

