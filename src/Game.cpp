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

void Game::run()
{
    while(!WindowShouldClose())
    {
        update();
        draw();
    }
}

void Game::draw()
{
    BeginDrawing();

    ClearBackground(SKYBLUE);

    player.draw();

    EndDrawing();
}

void Game::update()
{
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_SPACE))
    {
        player.jump();
    }

    player.update(dt);
}