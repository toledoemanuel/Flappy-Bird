#include "core/Game.h"
#include "raylib.h"

Game::Game()
{
    InitWindow(screenWidth, screenHeight, "Sky Flight");

    InitAudioDevice();

    textures.loadResources();

    if (IsAudioDeviceReady())
    {
        audioManager.loadResources();
        audioManager.playMusic();
    }

    SetTargetFPS(targetFps);

    gameplay.reset();
}

Game::~Game()
{
    textures.unloadResources();

    audioManager.unloadResources();
    if (IsAudioDeviceReady())
        CloseAudioDevice();

    CloseWindow();
}

void Game::run()
{
    while (!WindowShouldClose() && !exitRequested)
    {
        update();
        draw();
    }
}

void Game::draw()
{
    BeginDrawing();
    renderer.drawBackground(textures.getForestBackground());

    const Score& score = gameplay.getScore();
    if (state == GameState::MENU)
    {
        mainMenu.draw(score.getHighScore());
    }
    else if (state == GameState::INSTRUCTIONS)
    {
        instructionsScreen.draw();
    }
    else
    {
        renderer.drawGameplay(gameplay.getPlayer(), gameplay.getObstacles(), textures);
        scorePopups.draw();
        hud.draw(score.getPoints(), score.getHighScore());

        if (state == GameState::GAME_OVER)
            gameOverScreen.draw(score.getPoints(), score.getHighScore());
        else if (state == GameState::PAUSED)
            pauseMenu.draw(audioManager.getMusicVolume());
    }

    EndDrawing();
}

void Game::update()
{
    audioManager.updateMusic();

    switch (state)
    {
        case GameState::MENU:
        {
            const auto action = mainMenu.readInput();
            if (action == MainMenu::Action::START)
                startGame();
            else if (action == MainMenu::Action::INSTRUCTIONS)
                state = GameState::INSTRUCTIONS;
            else if (action == MainMenu::Action::EXIT)
                exitRequested = true;
            return;
        }
        case GameState::INSTRUCTIONS:
            if (instructionsScreen.readInput() == InstructionsScreen::Action::BACK)
                state = GameState::MENU;
            return;
        case GameState::GAME_OVER:
        {
            const auto action = gameOverScreen.readInput();
            if (action == GameOverScreen::Action::RESTART)
                startGame();
            else if (action == GameOverScreen::Action::MENU)
                state = GameState::MENU;
            return;
        }
        case GameState::PAUSED:
        {
            const auto action = pauseMenu.readInput();
            if (action == PauseMenu::Action::RESUME)
                state = GameState::PLAYING;
            else if (action == PauseMenu::Action::MENU)
                state = GameState::MENU;
            else if (action == PauseMenu::Action::RESTART)
                startGame();
            else if (action == PauseMenu::Action::VOLUME_UP)
                audioManager.setMusicVolume(audioManager.getMusicVolume() + 0.1f);
            else if (action == PauseMenu::Action::VOLUME_DOWN)
                audioManager.setMusicVolume(audioManager.getMusicVolume() - 0.1f);
            return;
        }
        case GameState::PLAYING:
            break;
    }

    if (IsKeyPressed(KEY_P))
    {
        state = GameState::PAUSED;
        return;
    }

    const bool jumpRequested = IsKeyPressed(KEY_SPACE);

    if (jumpRequested)
        audioManager.playFlap();

    const float dt = GetFrameTime();
    scorePopups.update(dt);

    const auto result = gameplay.update(dt, jumpRequested);
    if (result.collided)
    {
        audioManager.playHit();

        state = GameState::GAME_OVER;
        return;
    }

    if (result.coinsCollected > 0)
        audioManager.playCoin();

    for (int i = 0; i < result.coinsCollected; ++i)
    {
        scorePopups.add(gameplay.getPlayer().getPosition(), Gameplay::coinPoints);
    }
}

void Game::startGame()
{
    gameplay.reset();
    scorePopups.clear();
    state = GameState::PLAYING;
}
