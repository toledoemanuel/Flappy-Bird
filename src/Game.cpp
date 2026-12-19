#include "Game.h"
#include "raylib.h"
using namespace std;

// Fazemos isso pois Obstacle é um TAD e é atributo de Game. Como tem construtor que recebe parâmetros, precisamos
// fazer isso para não dar erro de compilação. Player não tem construtor com parâmetros, então não é necessário.
// OBS.: Poderíamos fazer isso também para os demais atributos, ficando: 
// Game::Game() : ScreenWidth(800)
//                ScreenHeigth(600)
//                Obstacle(700.0f, 600) ... 
// {
//   corpo do construtor
// }
// Isso é chamado de Lista de Inicialização

Game::Game() : Obstacle (700.0f, 600)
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
    Obstacle.draw();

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
    Obstacle.update(dt);
}
