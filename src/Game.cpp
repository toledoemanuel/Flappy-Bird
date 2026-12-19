#include "Game.h"
#include "raylib.h"
#include <algorithm>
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

Game::Game()
{
    screenWidth = 800;
    screenHeight = 600;
    targetFps = 60;
    spawnTimer = 0.0f;
    spawnInterval = 1.6f;
    state = GameState::MENU;

    InitWindow(screenWidth, screenHeight, "Sky Flight");

    SetTargetFPS(targetFps);

    spawnObstacle();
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

void Game::drawMenu()
{
    drawCenteredText("SKYFLIGHT", 160, 50, DARKBLUE);

    drawCenteredText("Press ENTER to play", 300, 24, BLACK);

    drawCenteredText("SPACEBAR - Boost", 400, 20, DARKGRAY);

    drawCenteredText(TextFormat("High Score: %d", score.getHighScore()), 460, 20, DARKBLUE);
}

void Game::draw()
{
    BeginDrawing();

    ClearBackground(SKYBLUE);

    if (state == GameState::MENU)
        drawMenu();
    
    else
    {
        player.draw();

        for (Obstacle& obstacle : obstacles)
        {
            obstacle.draw();
        }

        DrawText(
            TextFormat("Score: %d", score.getPoints()),
            20, 20, 30, BLACK
        );

        DrawText(
            TextFormat("High Score: %d", score.getHighScore()),
            20, 60, 20, BLACK
        );

        if (state == GameState::GAME_OVER)
        {
            drawCenteredText("GAME OVER", 250, 40, RED);
            drawCenteredText("Press R to restart", 310, 20, BLACK);
            drawCenteredText("Press M to return to menu", 350, 20, BLACK);
        }
    }

    EndDrawing();
}

void Game::update()
{
    if (state == GameState::MENU)
    {
        if (IsKeyPressed(KEY_ENTER))
            reset();
        return;
    }

    if (state == GameState::GAME_OVER)
    {
        if (IsKeyPressed(KEY_R))
            reset();
        else if (IsKeyPressed(KEY_M))
            state = GameState::MENU;
        return;
    }
    
    
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_SPACE))
    {
        player.jump();
    }

    player.update(dt);

    for (Obstacle& obstacle : obstacles)
    {
        obstacle.update(dt);
    }
    
    spawnTimer += dt;
    if (spawnTimer >= spawnInterval)
    {
        spawnObstacle();
        spawnTimer -= spawnInterval;
    }

    obstacles.erase(
        remove_if(
            obstacles.begin(),
            obstacles.end(),
            [](const Obstacle& obstacle)
            {
                return obstacle.isOffScreen();
            }
        ),
        obstacles.end()
    );

    if (checkCollision())
    {
        state = GameState::GAME_OVER;
        return;
    }

    updateScore();
}

void Game::spawnObstacle()
{
    // Mesma ideia do: obstacles.push_back(Obstacle(screenWidth, screenHeight)), só que sem precisar criar um objeto temporário
    obstacles.emplace_back(screenWidth, screenHeight);
}

bool Game::checkCollision() const
{
    Vector2 position = player.getPosition();
    float radius = player.getRadius();

    // verifica os limites (em cima e embaixo)
    if (position.y - radius <= 0 || position.y + radius >= screenHeight)
        return true;
    
    // verifica os obstáculos
    for (const Obstacle& obstacle : obstacles)
    {
        if (obstacle.checkCollision(player))
            return true;
    }

    return false;
}

void Game::reset()
{
    player.reset();
    score.reset();

    obstacles.clear();

    spawnTimer = 0.0f;

    spawnObstacle();

    state = GameState::PLAYING;
}

void Game::updateScore()
{
    for (Obstacle& obstacle : obstacles)
    {
        if (!obstacle.hasPassed() && obstacle.isBehind(player))
        {
            score.increment();
            obstacle.markAsPassed();
        }
    }
}

void Game::drawCenteredText(const char* text, int y, int fontSize, Color color)
{
    int textWidth = MeasureText(text, fontSize);

    int x = (screenWidth - textWidth) / 2;

    DrawText(text, x, y, fontSize, color);
}