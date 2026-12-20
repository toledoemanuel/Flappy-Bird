#include "core/Game.h"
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
    elapsedTime = 0.0f;
    state = GameState::MENU;

    InitWindow(screenWidth, screenHeight, "Sky Flight");

    InitAudioDevice();

    renderer.loadResources();

    if (IsAudioDeviceReady())
    {
        audioManager.loadResources();
        audioManager.playMusic();
    }

    SetTargetFPS(targetFps);

    spawnObstacle();
}

Game::~Game()
{
    renderer.unloadResources();

    audioManager.unloadResources();
    if (IsAudioDeviceReady())  
        CloseAudioDevice();

    CloseWindow();
}

void Game::run()
{
    while(!WindowShouldClose() && !exitRequested)
    {
        update();
        draw();
    }
}

void Game::draw()
{
    BeginDrawing();

    renderer.drawBackground();

    if (state == GameState::MENU)
        renderer.drawMenu(score.getHighScore());
    
    else if (state == GameState::INSTRUCTIONS)
        renderer.drawInstructions();

    else
    {
        for (Obstacle& obstacle : obstacles)
        {
            obstacle.draw(renderer.getWoodTexture(), renderer.getCoinTexture());
        }
        
        player.draw(renderer.getBirdTexture(), renderer.getBirdDownTexture());

        renderer.drawScorePopups();
        renderer.drawScore(score.getPoints(), score.getHighScore());

        if (state == GameState::GAME_OVER)
            renderer.drawGameOver(score.getPoints(), score.getHighScore());
    
        else if (state == GameState::PAUSED)
            renderer.drawPause(audioManager.getMusicVolume());
    }

    EndDrawing();
}

void Game::update()
{
    audioManager.updateMusic();

    if (state == GameState::MENU)
    {
        if (IsKeyPressed(KEY_ENTER) || renderer.getPlayButton().isClicked())
            reset();
        
        else if (renderer.getInstructionsButton().isClicked())
            state = GameState::INSTRUCTIONS;

        else if (renderer.getExitButton().isClicked())
            exitRequested = true;
        
        return;
    }

    if (state == GameState::INSTRUCTIONS)
    {
        if (renderer.getBackButton().isClicked() || IsKeyPressed(KEY_M))
            state = GameState::MENU;

        return;
    }

    if (state == GameState::GAME_OVER)
    {
        if (IsKeyPressed(KEY_R) || renderer.getGameOverRestartButton().isClicked())
            reset();
        
        else if (IsKeyPressed(KEY_M) || renderer.getGameOverMenuButton().isClicked())
            state = GameState::MENU;
        
        return;
    }
    
    if (state == GameState::PAUSED)
    {
        Vector2 mousePosition = GetMousePosition();

        bool mouseClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (IsKeyPressed(KEY_P) || renderer.getPauseResumeButton().isClicked())
            state = GameState::PLAYING;
        
        else if (IsKeyPressed(KEY_M) || renderer.getPauseMenuButton().isClicked())
            state = GameState::MENU;
        
        else if (IsKeyPressed(KEY_R) || renderer.getPauseRestartButton().isClicked())
            reset();
        
        else if (IsKeyPressed(KEY_RIGHT) || mouseClicked && CheckCollisionPointRec(mousePosition, renderer.getVolumeUpButton()))
            audioManager.setMusicVolume(audioManager.getMusicVolume() + 0.1f);

        else if (IsKeyPressed(KEY_LEFT) || mouseClicked && CheckCollisionPointRec(mousePosition, renderer.getVolumeDownButton()))
            audioManager.setMusicVolume(audioManager.getMusicVolume() - 0.1f);

        return;
    }

    if (state == GameState::PLAYING && IsKeyPressed(KEY_P))
    {
        state = GameState::PAUSED;
        return;
    }
    
    float dt = GetFrameTime();
    elapsedTime += dt;
    renderer.updateScorePopups(dt);

    if (IsKeyPressed(KEY_SPACE))
    {
        player.jump();
    }

    player.update(dt);
    float speed = getObstacleSpeed();

    for (Obstacle& obstacle : obstacles)
    {
        obstacle.update(dt,speed);
    }
    
    spawnInterval = getObstacleSpacing() / speed;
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

    for (Obstacle& obstacle : obstacles)
    {
        if (obstacle.checkCoinCollision(player.getPosition(), player.getRadius()))
        {
            score.increment(3);
            renderer.addScorePopup(player.getPosition(), 3);
        }
    }

    updateScore();
}

void Game::spawnObstacle()
{
    float gapHeight = getObstacleGap();

    // Mesma ideia do: obstacles.push_back(Obstacle(screenWidth, screenHeight)), só que sem precisar criar um objeto temporário
    obstacles.emplace_back(screenWidth, screenHeight, getObstacleGap());

    if (score.getPoints() >= 10)
    {
        if (GetRandomValue(1, 100) <= 35)
            obstacles.back().spawnCoin();
    }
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
    elapsedTime = 0.0f;

    spawnObstacle();
    renderer.clearScorePopups();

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

int Game::getDifficultyLevel() const
{
    return std::min(1 + score.getPoints() / 5, 7);
}

float Game::getObstacleSpeed() const
{
    return 200.0f + (getDifficultyLevel() - 1) * 25.0f;
}

float Game::getObstacleSpacing() const
{
    float initialSpacing = 320.0f;
    float minimumSpacing = 170.f;
    float reductionRate = 2.0f;

    return max(minimumSpacing, initialSpacing - reductionRate * elapsedTime);
}

float Game::getObstacleGap() const
{
    float initialGap = 200.0f;
    float minimumGap = 130.0f;
    float reductionRate = 1.0f;

    return max(minimumGap, initialGap - reductionRate * elapsedTime);
}